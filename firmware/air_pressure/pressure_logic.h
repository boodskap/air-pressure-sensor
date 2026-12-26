// What the air pressure difference sensor works out: numbers from the chip, and when a filter needs
// changing or a pressure has been too low for too long. It uses no Arduino code, so it can also be
// tested on a computer. Pressures are in tenths of a pascal.
#pragma once
#include <math.h>
#include <stddef.h>
#include <stdint.h>

namespace pressure {

constexpr uint32_t kMinute = 60000;

// The checksum that Sensirion's chips put after every two bytes.
inline uint8_t crc8(const uint8_t* data, size_t size) {
  uint8_t crc = 0xFF;
  while (size--) {
    crc ^= *data++;
    for (int i = 0; i < 8; i++) crc = crc & 0x80 ? (crc << 1) ^ 0x31 : crc << 1;
  }
  return crc;
}

struct Raw {
  int16_t counts;
  int16_t scale;  // counts for one pascal: 60 for the 500 Pa sensor, 240 for the 125 Pa one
};

// An answer is pressure, temperature and scale, each with its checksum. Returns false if it is
// damaged, or if it is not from a sensor that this program knows.
inline bool decode(const uint8_t d[9], Raw& out) {
  for (int i = 0; i < 9; i += 3) if (crc8(d + i, 2) != d[i + 2]) return false;
  out.counts = static_cast<int16_t>(d[0] << 8 | d[1]);
  out.scale = static_cast<int16_t>(d[6] << 8 | d[7]);
  return out.scale == 60 || out.scale == 240;
}

// The largest difference that the sensor is made for.
inline int32_t rangeOf(int16_t scale) { return scale == 240 ? 1250 : 5000; }

// The chip feels moving molecules, and is calibrated at 966 hPa. Higher up, the air is thinner and
// it reads too low, so the maker's correction is 966 / the real pressure.
inline float heightFactor(int32_t metres) {
  if (metres < 0) metres = 0;
  if (metres > 6000) metres = 6000;
  return 966.0f / (1013.25f * powf(1 - 2.25577e-5f * metres, 5.25588f));
}

// From the sum of several answers to a pressure. Beyond its range the sensor only knows "at least".
inline int32_t toPressure(int32_t sum, int count, int16_t scale, int32_t metres) {
  const float value = 10.0f * sum / count / scale;
  const float range = static_cast<float>(rangeOf(scale));
  const float kept = value > range ? range : value < -range ? -range : value;
  return static_cast<int32_t>(lroundf(kept * heightFactor(metres)));
}

// Both warnings need the pressure to stay beyond its limit, so that a door or a gust does not set
// them off. A limit of 0 turns a warning off.
class Watch {
 public:
  // now: millis(). range: the largest pressure that this sensor can tell.
  void read(int32_t value, uint32_t now, int32_t cloggedLimit, int32_t lowLimit, uint32_t delay, int32_t range) {
    // A limit that the sensor can't reach would never warn, so it warns at the end of its range.
    if (cloggedLimit > range) cloggedLimit = range;
    if (cloggedLimit <= 0) {
      clogged_ = false;
      above_.stop();
      clean_.stop();
    } else {
      // Without a fan the pressure says nothing about the filter, so what was known stays.
      const int32_t still = cloggedLimit / 4 < kFanOff ? cloggedLimit / 4 : kFanOff;
      if (above_.held(value >= cloggedLimit, now, delay)) clogged_ = true;
      if (clean_.held(value > still && value < cloggedLimit - cloggedLimit / 10, now, delay)) clogged_ = false;
    }
    if (lowLimit <= 0) {
      low_ = false;
      below_.stop();
      enough_.stop();
    } else {
      if (below_.held(value < lowLimit, now, delay)) low_ = true;
      if (enough_.held(value >= lowLimit, now, kMinute / 2)) low_ = false;
    }
  }
  // After a gap in the readings nothing is known about the time in between.
  void gap() {
    above_.stop();
    clean_.stop();
    below_.stop();
    enough_.stop();
  }
  bool clogged() const { return clogged_; }
  bool low() const { return low_; }

 private:
  static constexpr int32_t kFanOff = 50;  // 5 Pa
  class Timer {
   public:
    bool held(bool yes, uint32_t now, uint32_t needed) {
      if (!yes) {
        running_ = false;
        return false;
      }
      if (!running_) since_ = now;
      running_ = true;
      if (now - since_ < needed) return false;
      since_ = now - needed;  // stays true, also when millis() starts again
      return true;
    }
    void stop() { running_ = false; }

   private:
    bool running_ = false;
    uint32_t since_ = 0;
  };
  Timer above_, clean_, below_, enough_;
  bool clogged_ = false, low_ = false;
};

}  // namespace pressure
