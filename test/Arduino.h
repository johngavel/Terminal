#ifndef GAVEL_TERMINAL_TEST_ARDUINO_H
#define GAVEL_TERMINAL_TEST_ARDUINO_H

#include "Stream.h"

#include <cctype>
#include <cstdint>

inline bool isPrintable(char c) {
  return std::isprint(static_cast<unsigned char>(c)) != 0;
}

inline uint32_t& testMillisClock() {
  static uint32_t clk = 0;
  return clk;
}

inline uint32_t millis() {
  return ++testMillisClock();
}

inline void noInterrupts() {}
inline void interrupts() {}

#endif // GAVEL_TERMINAL_TEST_ARDUINO_H
