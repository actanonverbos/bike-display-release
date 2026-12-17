#pragma once

#include <stdint.h>

// Matches the website design palette. Values 0/1 preserve legacy NVS themes.
namespace design_options {
enum class Theme : uint8_t { Amber, Matrix, Circuit, Ice, Redline, Mono };
enum class Colour : uint8_t { Automatic, Red, Amber, Pink, Blue, Green, White };
enum class Target : uint8_t { Warning, Animation, Logo };
constexpr uint8_t kThemeCount = 6;
constexpr uint8_t kColourCount = 7;

constexpr uint32_t accent(Theme theme) {
  constexpr uint32_t values[] = {
      0xFFB21C, 0x36EC7D, 0xC8FF38, 0x61D7FF, 0xFF5148, 0xFFFFFF};
  return values[static_cast<uint8_t>(theme) % kThemeCount];
}
constexpr uint32_t colour(Colour choice, uint32_t automatic) {
  constexpr uint32_t values[] = {
      0, 0xFF5148, 0xFFB21C, 0xFF4D7A, 0x61D7FF, 0x36EC7D, 0xFFFFFF};
  return choice == Colour::Automatic ? automatic
      : values[static_cast<uint8_t>(choice) % kColourCount];
}
constexpr uint32_t warning(Theme theme, Colour choice) {
  constexpr uint32_t values[] = {
      0xFF5148, 0xFF4D7A, 0xFF4D7A, 0xFF56C7, 0xFFD43B, 0xC8FF38};
  return colour(choice, values[static_cast<uint8_t>(theme) % kThemeCount]);
}
constexpr const char* themeName(Theme theme) {
  constexpr const char* names[] = {"RALLY", "MATRIX", "CIRCUIT", "ICE", "REDLINE", "MONO"};
  return names[static_cast<uint8_t>(theme) % kThemeCount];
}
constexpr const char* colourName(Colour choice) {
  constexpr const char* names[] = {"AUTO", "RED", "AMBER", "PINK", "BLUE", "GREEN", "WHITE"};
  return names[static_cast<uint8_t>(choice) % kColourCount];
}
constexpr uint8_t backgroundOpacity(uint8_t percent) {
  return (percent > 100 ? 100 : percent) * 255 / 100;
}
}  // namespace design_options
