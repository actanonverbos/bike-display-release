#pragma once

#include <algorithm>
#include <chrono>
#include <cstdarg>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <thread>

#ifndef PROGMEM
#define PROGMEM
#endif

namespace nova_sim_clock {
uint32_t millis();
uint32_t micros();
void advance(uint32_t milliseconds);
void useRealtime(bool enabled);
}

inline uint32_t millis() { return nova_sim_clock::millis(); }
inline uint32_t micros() { return nova_sim_clock::micros(); }
inline void delay(uint32_t milliseconds) {
  if (milliseconds) std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}
template <typename T, typename L, typename H> constexpr T constrain(T value, L low, H high) {
  return value < low ? static_cast<T>(low) : value > high ? static_cast<T>(high) : value;
}
template <typename T, typename U, typename V>
constexpr auto min(T left, U right) { return std::min<V>(left, right); }
template <typename T> constexpr T min(T left, T right) { return std::min(left, right); }
template <typename T> constexpr T max(T left, T right) { return std::max(left, right); }
inline long map(long value, long inLow, long inHigh, long outLow, long outHigh) {
  return (value - inLow) * (outHigh - outLow) / (inHigh - inLow) + outLow;
}

class DesktopSerial {
 public:
  void begin(unsigned long) {}
  void println(const char* text) { std::fprintf(stderr, "%s\n", text); }
  void print(const char* text) { std::fputs(text, stderr); }
  void write(char value) { std::fputc(value, stderr); }
  size_t write(const uint8_t*, size_t size) { return size; }
  int printf(const char* format, ...) {
    va_list args; va_start(args, format);
    const int result = std::vfprintf(stderr, format, args);
    va_end(args); return result;
  }
};
inline DesktopSerial Serial;

class DesktopEsp {
 public:
  size_t getFreeHeap() const { return 8U * 1024U * 1024U; }
  size_t getFreePsram() const { return 8U * 1024U * 1024U; }
  size_t getPsramSize() const { return 8U * 1024U * 1024U; }
  size_t getFlashChipSize() const { return 16U * 1024U * 1024U; }
};
inline DesktopEsp ESP;
