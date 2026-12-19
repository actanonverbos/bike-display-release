#pragma once

#include <stddef.h>
#include <stdint.h>

// ST7796S initialization adapted from Adafruit_ST7796S.cpp at commit
// d568339f957380ceb05dda57f6712c2704a6394f. The upstream implementation is
// Copyright (c) 2025 Limor Fried/Ladyada for Adafruit Industries and is
// distributed under the MIT License. See THIRD_PARTY_NOTICES.md.
//
// Nova adds only the final inversion and landscape-orientation commands that
// Adafruit issues immediately after its table-driven initialization.
namespace st7796s_init {
using CommandData = void (*)(uint8_t, const uint8_t*, size_t);
using Command = void (*)(uint8_t);
using Delay = void (*)(uint32_t);

inline void apply(CommandData commandData, Command command, Delay wait) {
  command(0x01);  // Software reset.
  wait(150);

  const uint8_t unlock1[] = {0xC3};
  commandData(0xF0, unlock1, sizeof(unlock1));
  const uint8_t unlock2[] = {0x96};
  commandData(0xF0, unlock2, sizeof(unlock2));
  const uint8_t vcom[] = {0x1C};
  commandData(0xC5, vcom, sizeof(vcom));
  const uint8_t memoryAccess[] = {0x48};
  commandData(0x36, memoryAccess, sizeof(memoryAccess));
  const uint8_t rgb565[] = {0x55};
  commandData(0x3A, rgb565, sizeof(rgb565));
  const uint8_t interfaceControl[] = {0x80};
  commandData(0xB0, interfaceControl, sizeof(interfaceControl));
  const uint8_t inversionControl[] = {0x00};
  commandData(0xB4, inversionControl, sizeof(inversionControl));
  const uint8_t displayFunction[] = {0x80, 0x02, 0x3B};
  commandData(0xB6, displayFunction, sizeof(displayFunction));
  const uint8_t entryMode[] = {0xC6};
  commandData(0xB7, entryMode, sizeof(entryMode));
  const uint8_t lock1[] = {0x69};
  commandData(0xF0, lock1, sizeof(lock1));
  const uint8_t lock2[] = {0x3C};
  commandData(0xF0, lock2, sizeof(lock2));

  command(0x11);  // Exit sleep.
  wait(150);
  command(0x29);  // Display on.
  wait(150);
  command(0x21);  // Match Adafruit's ST7796S inversion setting.

  // Rotation 1, BGR: 480 x 320 landscape on the portrait-native panel.
  const uint8_t landscape[] = {0x28};
  commandData(0x36, landscape, sizeof(landscape));
}
}  // namespace st7796s_init
