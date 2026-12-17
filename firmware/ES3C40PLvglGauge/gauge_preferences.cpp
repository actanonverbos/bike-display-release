#include "gauge_ui.h"
#include "display_port.h"
#include "state_store.h"

namespace gauge_ui {
void setTheme(Theme theme) {
  if (static_cast<uint8_t>(theme) >= design_options::kThemeCount || state().theme == theme) return;
  state().theme = theme;
  state_store::markDirty();
  preferencesChanged(true);
}
void setLayout(Layout layout) {
  if (static_cast<uint8_t>(layout) >= design_catalog::kLayoutCount) return;
  if (state().layout == layout) return;
  state().layout = layout;
  state_store::markDirty();
  preferencesChanged();
}
void setPattern(design_catalog::Pattern pattern) {
  if (static_cast<uint8_t>(pattern) >= design_catalog::kPatternCount || state().pattern == pattern) return;
  state().pattern = pattern;
  state_store::markDirty();
  preferencesChanged(false, true);
}
void setBrightness(uint8_t percent) {
  percent = constrain(percent, 5, 100);
  if (state().brightness == percent) return;
  state().brightness = percent;
  display_port::setBrightness(percent);
  state_store::markDirty();
  preferencesChanged();
}
void setBackgroundEnabled(bool enabled) {
  if (state().backgroundEnabled == enabled) return;
  state().backgroundEnabled = enabled;
  state_store::markDirty();
  preferencesChanged(false, true);
}
void setBackgroundIntensity(uint8_t percent) {
  percent = constrain(percent, 0, 100);
  if (state().backgroundIntensity == percent) return;
  state().backgroundIntensity = percent;
  state_store::markDirty();
  preferencesChanged(false, true);
}
void setDesignColour(design_options::Target target, Colour colour) {
  if (static_cast<uint8_t>(colour) >= design_options::kColourCount) return;
  Colour* setting = target == design_options::Target::Warning ? &state().warningColour
      : target == design_options::Target::Animation ? &state().animationColour
                                                   : &state().logoColour;
  if (*setting == colour) return;
  *setting = colour;
  state_store::markDirty();
  preferencesChanged(target == design_options::Target::Warning,
                     target == design_options::Target::Animation);
}
void setSmoothTransitions(bool) {
  // Retain USB protocol compatibility, but never restore retired page fades.
  state().smoothTransitions = false;
}
}  // namespace gauge_ui
