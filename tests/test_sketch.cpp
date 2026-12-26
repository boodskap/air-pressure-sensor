// Runs the sketch itself against a pretend SDP810 on the I2C wires. Runs on a computer:
// tests/run.sh
#include <cstdio>
#include <cstdlib>

#include "air_pressure.ino"

static int failures_ = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures_++; } } while (0)

uint32_t fakeMs = 0;
uint16_t fakeBatteryMv = 4000;
int32_t changed[256];

// ---------- The pretend chip ----------

struct FakeChip {
  bool fitted = true;
  int damaged = -1;  // which byte of its answer
  uint8_t address = 0x25;
  float pascal = 40, noise = 0;
  int16_t scale = 60;
  uint32_t readings = 0;

  bool powered = false;
  uint32_t poweredAt = 0, poweredFor = 0;
  bool hostClock = true, hostData = true;  // true: let go
  bool pullData = false;                   // the chip pulls the data wire down
  enum { kIdle, kAddress, kWrite, kRead } state = kIdle;
  int bits = 0, sent = 0;
  uint8_t shift = 0, command[2] = {}, commandSize = 0, reply[9] = {};
  bool acknowledging = false, ready = false;
  uint32_t readyAt = 0;

  bool data() const { return powered && hostData && !pullData; }

  void put(int at, int32_t v) {
    reply[at] = uint8_t(v >> 8);
    reply[at + 1] = uint8_t(v);
    reply[at + 2] = pressure::crc8(reply + at, 2);
  }
  void fill() {
    int32_t counts = lroundf((pascal + (readings++ % 2 ? noise : -noise)) * scale);
    if (counts > 32767) counts = 32767;
    if (counts < -32768) counts = -32768;
    put(0, counts);
    put(3, 27 * 200);
    put(6, scale);
    if (damaged >= 0) reply[damaged] ^= 1;
  }
  void power(bool on) {
    if (on && !powered) {
      poweredAt = fakeMs;
      state = kIdle;
      pullData = acknowledging = ready = false;
    }
    if (!on && powered) poweredFor += fakeMs - poweredAt;
    powered = on;
  }
  void wires(bool clock, bool dataWire) {
    const bool oldClock = hostClock, oldData = hostData;
    hostClock = clock;
    hostData = dataWire;
    if (!fitted || !powered || fakeMs - poweredAt < 25) return;
    if (oldClock && clock && oldData && !dataWire) {  // start
      state = kAddress;
      bits = 0;
      acknowledging = pullData = false;
      return;
    }
    if (oldClock && clock && !oldData && dataWire) {  // stop
      if (state == kWrite && commandSize) {
        ready = commandSize == 2 && command[0] == 0x36 && command[1] == 0x2F;
        readyAt = fakeMs + 47;
      }
      state = kIdle;
      return;
    }
    if (!oldClock && clock) rise();
    if (oldClock && !clock) fall();
  }

 private:
  void rise() {
    if (state == kIdle || acknowledging) {
      if (state == kRead && acknowledging && hostData) state = kIdle;  // the host has had enough
      return;
    }
    if (state != kRead) shift = shift << 1 | hostData;
    bits++;
  }
  void fall() {
    if (state == kIdle) {
      pullData = false;
      return;
    }
    if (acknowledging) {
      acknowledging = pullData = false;
      bits = 0;
      if (state == kAddress) {
        state = shift & 1 ? kRead : kWrite;
        commandSize = 0;
        sent = 0;
      } else if (state == kRead) {
        sent++;
      }
      if (state == kRead) offer();
      return;
    }
    if (bits < 8) {
      if (state == kRead) offer();
      return;
    }
    acknowledging = true;
    pullData = false;
    if (state == kAddress) {
      const bool mine = shift >> 1 == address && (!(shift & 1) || (ready && fakeMs >= readyAt));
      if (!mine) {
        state = kIdle;
        acknowledging = false;
        return;
      }
      if (shift & 1) fill();
      pullData = true;
    } else if (state == kWrite) {
      if (commandSize < 2) command[commandSize++] = shift;
      pullData = true;
    }
  }
  void offer() { pullData = sent < 9 && !(reply[sent] >> (7 - bits) & 1); }
};
static FakeChip chip;

static uint8_t mode[8] = {}, level[8] = {};
static void apply() {
  chip.power(mode[D0] == OUTPUT_H0H1 && level[D0] == HIGH);
  CHECK(!(mode[D0] == OUTPUT && level[D0] == HIGH));  // too weak for this sensor
  // Unpowered, the pull-ups are at 0 V. Nobody may push a wire up, or it would feed the chip.
  CHECK(!(mode[D6] == OUTPUT && level[D6] == HIGH) && !(mode[D7] == OUTPUT && level[D7] == HIGH));
  chip.wires(mode[D6] != OUTPUT && mode[D6] != INPUT_PULLDOWN, mode[D7] != OUTPUT && mode[D7] != INPUT_PULLDOWN);
}
void pinMode(uint8_t pin, uint8_t m) { mode[pin] = m; apply(); }
void digitalWrite(uint8_t pin, uint8_t l) { level[pin] = l; apply(); }
int digitalRead(uint8_t pin) { return pin == D7 && chip.data() ? HIGH : LOW; }

// ---------- The sensor's life ----------

static int earlyReports = 0;
static bool receiverThere = true;
static sensorlink::Report round() {
  sensorlink::Report r;
  measure(r, 25);
  reported(receiverThere);
  return r;
}
// Sleeps as sensor_node.h does. The report of an early wake is sent at once.
static void sleepMinutes(uint32_t minutes) {
  const uint32_t start = millis();
  while (millis() - start < minutes * 60000) {
    if (reportNow()) {
      earlyReports++;
      round();
    }
    delay(2000);
  }
}
static int32_t value(const sensorlink::Report& r, uint8_t code) { return r.values.get(code, -9999); }

static void set(uint8_t code, int32_t v) { changed[code] = v; }

int main() {
  for (int32_t& c : changed) c = kSame;
  setup();
  CHECK(!chip.powered);

  // Both sensors, both addresses, both signs. At sea level the maker's correction takes off 4.7 %.
  for (int kind = 0; kind < 4; kind++) {
    chip.scale = kind & 1 ? 240 : 60;
    chip.address = kind & 2 ? 0x26 : 0x25;
    chip.pascal = kind & 1 ? 100 : -100;
    chip.noise = 7;  // a gust: the mean has to be right
    const sensorlink::Report r = round();
    CHECK(r.values.count == 4 && r.values.list[0].code == sensorlink::kPressureDifference);
    CHECK(r.values.list[0].value == (kind & 1 ? 953 : -953));
    CHECK(value(r, sensorlink::kClogged) == 0 && value(r, sensorlink::kAlarm) == 0 && value(r, sensorlink::kSensorFault) == 0);
    CHECK(!chip.powered);
  }
  chip.scale = 60;
  chip.address = 0x25;
  chip.noise = 0;
  set(sensorlink::kHeightM, 920);  // Bengaluru
  set(sensorlink::kOffset, -5);
  CHECK(abs(value(round(), sensorlink::kPressureDifference) - (1065 - 5)) <= 2);
  set(sensorlink::kHeightM, 0);
  set(sensorlink::kOffset, 0);

  // Power only while it is read: under half a second a minute
  chip.pascal = 120;
  round();
  chip.poweredFor = 0;
  earlyReports = 0;
  sleepMinutes(60);
  CHECK(chip.poweredFor > 0 && chip.poweredFor < 60 * 500);
  CHECK(earlyReports == 0);

  // A filter fills up. Told once, after five minutes, and tried again until it is heard
  chip.pascal = 300;
  sleepMinutes(4);
  CHECK(earlyReports == 0);
  receiverThere = false;
  sleepMinutes(3);
  CHECK(earlyReports > 1);
  receiverThere = true;
  sleepMinutes(1);
  earlyReports = 0;
  sleepMinutes(120);
  CHECK(earlyReports == 0 && value(round(), sensorlink::kClogged) == 1);
  // The fan is off for the night: that is no new filter
  chip.pascal = 0;
  sleepMinutes(8 * 60);
  CHECK(earlyReports == 0 && value(round(), sensorlink::kClogged) == 1);
  // A new filter
  chip.pascal = 110;
  sleepMinutes(8);
  CHECK(earlyReports == 1 && value(round(), sensorlink::kClogged) == 0);

  // Beyond the sensor's range
  chip.pascal = 800;
  CHECK(value(round(), sensorlink::kPressureDifference) == 4767);
  chip.pascal = 110;
  round();

  // A clean room that has to stay above 10 Pa. A door for two minutes is no alarm, a stopped fan is
  set(sensorlink::kCloggedPa, 0);
  set(sensorlink::kLowPa, 10);
  chip.pascal = 15;
  sleepMinutes(10);
  earlyReports = 0;
  chip.pascal = 1;
  sleepMinutes(2);
  chip.pascal = 15;
  sleepMinutes(30);
  CHECK(earlyReports == 0);
  chip.pascal = 1;
  sleepMinutes(8);
  CHECK(earlyReports == 1 && value(round(), sensorlink::kAlarm) == 1);
  chip.pascal = 15;
  sleepMinutes(4);
  CHECK(earlyReports == 2 && value(round(), sensorlink::kAlarm) == 0);
  // Swapped hoses read below zero, so they alarm too
  chip.pascal = -15;
  sleepMinutes(8);
  CHECK(value(round(), sensorlink::kAlarm) == 1);
  chip.pascal = 15;
  sleepMinutes(4);

  // A wire comes off: after three failed readings it says so, and gives no old number
  earlyReports = 0;
  chip.fitted = false;
  sleepMinutes(4);
  CHECK(earlyReports == 1);
  sensorlink::Report r = round();
  CHECK(value(r, sensorlink::kSensorFault) == 1 && !r.values.find(sensorlink::kPressureDifference));
  chip.fitted = true;
  sleepMinutes(2);
  CHECK(earlyReports == 2 && value(round(), sensorlink::kSensorFault) == 0);
  // Damaged answers, and a chip that nobody knows, are not believed
  for (int i = 0; i < 9; i++) {
    chip.damaged = i;
    CHECK(!round().values.find(sensorlink::kPressureDifference));
  }
  chip.damaged = -1;
  chip.scale = 20;
  CHECK(!round().values.find(sensorlink::kPressureDifference));
  chip.scale = 60;
  round();

  // An empty battery is left alone
  fakeBatteryMv = 3200;
  sleepMinutes(2);
  chip.poweredFor = 0;
  sleepMinutes(60);
  CHECK(chip.poweredFor == 0);

  std::printf(failures_ ? "%d checks failed\n" : "Sketch: all checks passed\n", failures_);
  return failures_ ? EXIT_FAILURE : EXIT_SUCCESS;
}
