#include <cstdint>
#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>

#include "st7796s_init.h"

namespace {
std::vector<std::string> events;

std::string hexByte(uint8_t value) {
  constexpr char digits[] = "0123456789ABCDEF";
  std::string result = "00";
  result[0] = digits[value >> 4];
  result[1] = digits[value & 0x0F];
  return result;
}

void commandData(uint8_t command, const uint8_t* values, size_t count) {
  std::string event = "C" + hexByte(command);
  for (size_t index = 0; index < count; ++index) {
    event += ":" + hexByte(values[index]);
  }
  events.push_back(event);
}

void command(uint8_t value) { events.push_back("C" + hexByte(value)); }

void wait(uint32_t milliseconds) {
  events.push_back("D" + std::to_string(milliseconds));
}

void require(bool condition, const char* message) {
  if (!condition) {
    std::cerr << "FAIL: " << message << '\n';
    std::exit(1);
  }
}
}  // namespace

int main() {
  st7796s_init::apply(commandData, command, wait);
  const std::vector<std::string> expected = {
      "C01",       "D150",       "CF0:C3",       "CF0:96",
      "CC5:1C",    "C36:48",     "C3A:55",       "CB0:80",
      "CB4:00",    "CB6:80:02:3B", "CB7:C6",     "CF0:69",
      "CF0:3C",    "C11",        "D150",         "C29",
      "D150",      "C21",        "C36:28",
  };
  require(events == expected, "ST7796S command contract changed");
  std::cout << "PASS: licensed ST7796S initialization contract\n";
}
