// Reads a Sensirion SDP810 (or SDP800) differential pressure sensor, for 500 Pa or 125 Pa. The sensor
// gets its power from a pin, so it takes nothing between readings and starts afresh each time. The
// radio uses the XIAO's usual I2C pins, so this speaks I2C on two others, slowly and in plain code.
// It needs a 10 kOhm resistor from each of the two wires to the sensor's supply.
#pragma once
#include <Arduino.h>

#include "pressure_logic.h"

class SdpSensor {
 public:
  SdpSensor(uint8_t power, uint8_t clock, uint8_t data) : power_(power), clock_(clock), data_(data) {}

  void begin() { off(); }

  // The mean of several answers. Returns false unless all of them arrived whole.
  bool read(int32_t metres, int32_t& value, int32_t& range) {
    for (int attempt = 0; attempt < 3; attempt++) {
      // The second address belongs to the SDP801 and SDP811.
      const uint8_t address = attempt == 1 ? 0x26 : 0x25;
      on();
      int32_t sum = 0;
      pressure::Raw raw = {0, 0};
      int count = 0;
      while (count < kAnswers && measure(address, raw)) {
        sum += raw.counts;
        count++;
      }
      off();
      if (count < kAnswers) continue;
      value = pressure::toPressure(sum, count, raw.scale, metres);
      range = pressure::rangeOf(raw.scale);
      return true;
    }
    return false;
  }

 private:
  static constexpr int kAnswers = 8;

  bool measure(uint8_t address, pressure::Raw& out) {
    start();
    // One reading of the pressure difference, corrected for temperature, without holding the clock
    const bool asked = write(address << 1) && write(0x36) && write(0x2F);
    stop();
    if (!asked) return false;
    delay(50);
    start();
    if (!write(address << 1 | 1)) {
      stop();
      return false;
    }
    uint8_t answer[9];
    for (int i = 0; i < 9; i++) answer[i] = readByte(i < 8);
    stop();
    return pressure::decode(answer, out);
  }

  // ---------- Power ----------

  void on() {
    pinMode(clock_, INPUT);
    pinMode(data_, INPUT);
    pinMode(power_, OUTPUT_H0H1);  // the strong setting first: the sensor takes up to 5.5 mA
    digitalWrite(power_, HIGH);
    delay(30);
  }
  void off() {
    digitalWrite(power_, LOW);
    pinMode(power_, OUTPUT);
    // The pull-ups hang on the power pin, so all three wires are at 0 V now.
    pinMode(clock_, INPUT_PULLDOWN);
    pinMode(data_, INPUT_PULLDOWN);
    delay(5);
  }

  // ---------- I2C: a wire is pulled to 0 V, or let go ----------

  void low(uint8_t pin) {
    digitalWrite(pin, LOW);
    pinMode(pin, OUTPUT);
    delayMicroseconds(5);
  }
  void release(uint8_t pin) {
    pinMode(pin, INPUT);
    delayMicroseconds(5);
  }
  void start() {
    release(data_);
    release(clock_);
    low(data_);
    low(clock_);
  }
  void stop() {
    low(data_);
    release(clock_);
    release(data_);
  }
  bool readBit() {
    release(data_);
    release(clock_);
    const bool bit = digitalRead(data_) == HIGH;
    low(clock_);
    return bit;
  }
  void writeBit(bool bit) {
    if (bit) release(data_);
    else low(data_);
    release(clock_);
    low(clock_);
  }
  // Returns whether the chip acknowledged it.
  bool write(uint8_t byte) {
    for (int i = 7; i >= 0; i--) writeBit(byte >> i & 1);
    return !readBit();
  }
  uint8_t readByte(bool more) {
    uint8_t byte = 0;
    for (int i = 0; i < 8; i++) byte = byte << 1 | readBit();
    writeBit(!more);
    return byte;
  }

  uint8_t power_, clock_, data_;
};
