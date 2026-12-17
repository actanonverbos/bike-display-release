#pragma once

namespace startup_ui {
void begin();
void show(bool hold = false);
void refresh();
void cancelHold();
bool holding();
bool tick();
}  // namespace startup_ui
