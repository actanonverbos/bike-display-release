#pragma once

#include <Arduino.h>

namespace gauge_ui { struct State; }

namespace state_store {
void begin(gauge_ui::State& state);
void markDirty();
void tick(const gauge_ui::State& state, uint32_t now);
}  // namespace state_store
