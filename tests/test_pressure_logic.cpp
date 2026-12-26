// Runs on a computer: tests/run.sh
#include <cstdio>
#include <cstdlib>
#include "../firmware/air_pressure/pressure_logic.h"

using namespace pressure;
static int failures = 0;
#define CHECK(x) do { if (!(x)) { std::printf("FAILED line %d: %s\n", __LINE__, #x); failures++; } } while (0)

struct Bench {
  Watch watch;
  uint32_t now;
  int32_t clogged = 2500, low = 0, range = 5000;
  uint32_t delay = 5 * kMinute;
  explicit Bench(uint32_t start = 0) : now(start) {}
  // One reading a minute, as in the sketch
  void hold(int32_t value, int minutes) {
    for (int i = 0; i < minutes; i++) {
      watch.read(value, now, clogged, low, delay, range);
      now += kMinute;
    }
  }
};

int main() {
  // Example from the chips' data sheets
  const uint8_t beef[2] = {0xBE, 0xEF};
  CHECK(crc8(beef, 2) == 0x92);

  // The correction for thin air: 1 where the sensor is calibrated, about 400 m up
  CHECK(fabsf(heightFactor(400) - 1) < 0.002f);
  CHECK(fabsf(heightFactor(0) - 0.953f) < 0.001f);
  CHECK(heightFactor(-5) == heightFactor(0) && heightFactor(9000) == heightFactor(6000));
  CHECK(heightFactor(2240) > 1.2f && heightFactor(2240) < 1.27f);  // Ooty
  CHECK(toPressure(8 * 600, 8, 60, 400) == 100);
  CHECK(toPressure(-8 * 32768, 8, 60, 0) == -toPressure(8 * 32767, 8, 60, 0));

  {  // Exactly at the limit counts, just below it does not
    Bench a, b;
    a.hold(2500, 6);
    b.hold(2499, 600);
    CHECK(a.watch.clogged() && !b.watch.clogged());
  }
  {  // Around the limit it does not flicker: it ends only 10 % below
    Bench b;
    b.hold(2600, 10);
    for (int i = 0; i < 50; i++) {
      b.hold(2450, 10);
      CHECK(b.watch.clogged());
      b.hold(2550, 10);
      CHECK(b.watch.clogged());
    }
    b.hold(2200, 5);
    CHECK(b.watch.clogged());
    b.hold(2200, 2);
    CHECK(!b.watch.clogged());
  }
  {  // The fan's daily start is a short peak and no clogged filter
    Bench b;
    for (int day = 0; day < 5; day++) {
      b.hold(3200, 3);
      b.hold(1500, 600);
      b.hold(0, 800);
      CHECK(!b.watch.clogged());
    }
  }
  {  // A very low limit can end as well
    Bench b;
    b.clogged = 40;
    b.hold(45, 7);
    CHECK(b.watch.clogged());
    b.hold(20, 7);
    CHECK(!b.watch.clogged());
  }
  {  // A limit above what the sensor can tell warns at the end of its range
    Bench b;
    b.range = 1250;
    b.hold(1250, 7);
    CHECK(b.watch.clogged());
  }
  {  // Turned off, a warning ends at once
    Bench b;
    b.low = 100;
    b.hold(3000, 7);
    b.hold(20, 7);
    CHECK(b.watch.clogged() && b.watch.low());
    b.clogged = b.low = 0;
    b.hold(20, 1);
    CHECK(!b.watch.clogged() && !b.watch.low());
  }
  {  // A gap in the readings is not taken for time below the limit
    Bench b;
    b.low = 100;
    b.hold(20, 2);
    b.watch.gap();
    b.now += 600 * kMinute;
    b.hold(20, 3);
    CHECK(!b.watch.low());
    b.hold(20, 4);
    CHECK(b.watch.low());
  }
  {  // The clock starting again after 49 days changes nothing
    Bench b(0u - 3 * kMinute);
    b.hold(3000, 10);
    CHECK(b.watch.clogged());
  }

  std::printf(failures ? "%d checks failed\n" : "Pressure logic: all checks passed\n", failures);
  return failures ? EXIT_FAILURE : EXIT_SUCCESS;
}
