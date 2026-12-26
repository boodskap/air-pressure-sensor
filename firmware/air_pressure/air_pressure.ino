// Air pressure difference sensor: Seeed XIAO nRF52840 + Wio-SX1262 + a Sensirion SDP810. It reads the
// pressure between its two hoses once a minute, and warns when a filter needs changing or when the
// pressure stays too low. Sleeping, radio, LoRaWAN and settings are in sensor_node.h, which every
// sensor product shares.
#include "pressure_logic.h"
#include "sdp_sensor.h"
#include "sensor_node.h"

// The sensor's supply. Cut the XIAO's D0 pin before the radio board goes on (see the README), or the
// radio board's 10 kOhm resistor drains the battery while this pin is low.
constexpr uint8_t PIN_POWER = D0;
constexpr uint8_t PIN_CLOCK = D6;  // SCL
constexpr uint8_t PIN_DATA = D7;   // SDA

constexpr uint8_t FAULT_AFTER = 3;  // failed readings in a row, so that one bad moment is no fault

SdpSensor sensor(PIN_POWER, PIN_CLOCK, PIN_DATA);
pressure::Watch watch;
int32_t latest = 0;        // tenths of a pascal
bool haveReading = false;  // the last try worked
uint8_t failures = 0;
bool triedOnce = false;
uint32_t triedAt = 0;

struct State {
  bool clogged, low, fault;
  bool operator!=(const State& o) const { return clogged != o.clogged || low != o.low || fault != o.fault; }
};
State measured = {false, false, false};  // what the report that is on its way says
State told = {false, false, false};      // what the last report that arrived said

State now() { return {watch.clogged(), watch.low(), failures >= FAULT_AFTER}; }

void sample() {
  int32_t range = 0;
  haveReading = sensor.read(setting(sensorlink::kHeightM), latest, range);
  triedAt = millis();
  triedOnce = true;
  if (!haveReading) {
    if (failures < FAULT_AFTER && ++failures == FAULT_AFTER) watch.gap();
    return;
  }
  failures = 0;
  latest += setting(sensorlink::kOffset);
  watch.read(latest, triedAt, setting(sensorlink::kCloggedPa) * 10, setting(sensorlink::kLowPa) * 10,
             setting(sensorlink::kAlarmDelayMin) * pressure::kMinute, range);
}

// ---------- What sensor_node.h asks for ----------

void prepareSensor() { sensor.begin(); }

// Asked every two seconds while the sensor sleeps.
bool reportNow() {
  if (!triedOnce || millis() - triedAt >= SAMPLE_EVERY_MS) {
    if (readBatteryMv() < BATTERY_STOP_MV) {
      triedAt = millis();  // look again later
      watch.gap();
    } else {
      sample();
    }
  }
  return now() != told;
}

void measure(sensorlink::Report& report, float) {
  sample();
  // The receiver takes the first value as the main one.
  if (haveReading) report.values.add(sensorlink::kPressureDifference, latest);
  measured = now();
  report.values.add(sensorlink::kClogged, measured.clogged);
  report.values.add(sensorlink::kAlarm, measured.low);
  report.values.add(sensorlink::kSensorFault, measured.fault);
}

void reported(bool delivered) {
  if (delivered) told = measured;
}

void setup() { beginNode(); }
void loop() { runNode(); }
