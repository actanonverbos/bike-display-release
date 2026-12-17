#pragma once

#include <stddef.h>
#include <stdint.h>

// Isolated panel-specific register sequence from LCDWIKI's official ES3C40P
// ST7796_Init.txt (retrieved 2026-12-17):
// https://www.lcdwiki.com/res/ES3C40P/ST7796_Init.txt
//
// The official file states no software licence. Keep this file outside any
// first-party licence grant until LCDWIKI supplies permission or it is replaced
// by a separately licensed, panel-verified implementation. See THIRD_PARTY_NOTICES.md.
namespace lcdwiki_st7796_init {
using CommandData = void (*)(uint8_t, const uint8_t*, size_t);
using Command = void (*)(uint8_t);
using Delay = void (*)(uint32_t);

inline void apply(CommandData commandData, Command command, Delay wait) {
  const uint8_t unlock1[] = {0xC3}; commandData(0xF0, unlock1, 1);
  const uint8_t unlock2[] = {0x96}; commandData(0xF0, unlock2, 1);
  const uint8_t madctl[] = {0x48}; commandData(0x36, madctl, 1);
  const uint8_t format[] = {0x05}; commandData(0x3A, format, 1);
  const uint8_t interface[] = {0x80}; commandData(0xB0, interface, 1);
  const uint8_t displayFunction[] = {0x00, 0x02}; commandData(0xB6, displayFunction, 2);
  const uint8_t blanking[] = {0x02, 0x03, 0x00, 0x04}; commandData(0xB5, blanking, 4);
  const uint8_t frameRate[] = {0x80, 0x10}; commandData(0xB1, frameRate, 2);
  const uint8_t inversion[] = {0x00}; commandData(0xB4, inversion, 1);
  const uint8_t entry[] = {0xC6}; commandData(0xB7, entry, 1);
  const uint8_t vcom[] = {0x1C}; commandData(0xC5, vcom, 1);
  const uint8_t equalize[] = {0x31}; commandData(0xE4, equalize, 1);
  const uint8_t timing[] = {0x40, 0x8A, 0x00, 0x00, 0x29, 0x19, 0xA5, 0x33};
  commandData(0xE8, timing, sizeof(timing));
  const uint8_t power[] = {0xA7}; commandData(0xC2, power, 1);
  const uint8_t gammaPositive[] = {0xF0,0x09,0x13,0x12,0x12,0x2B,0x3C,
                                   0x44,0x4B,0x1B,0x18,0x17,0x1D,0x21};
  commandData(0xE0, gammaPositive, sizeof(gammaPositive));
  const uint8_t gammaNegative[] = {0xF0,0x09,0x13,0x0C,0x0D,0x27,0x3B,
                                   0x44,0x4D,0x0B,0x17,0x17,0x1D,0x21};
  commandData(0xE1, gammaNegative, sizeof(gammaNegative));
  command(0x21);
  const uint8_t lock1[] = {0x3C}; commandData(0xF0, lock1, 1);
  const uint8_t lock2[] = {0x69}; commandData(0xF0, lock2, 1);
  command(0x13);
  command(0x11);
  wait(120);
  command(0x29);
  wait(20);
  // MV + BGR; mirrored landscape compensates for this panel's scan direction.
  const uint8_t landscape[] = {0x28}; commandData(0x36, landscape, 1);
}
}  // namespace lcdwiki_st7796_init
