#include "state_store.h"

#include <Preferences.h>

#include "gauge_ui.h"
#include "rpm_scale.h"

namespace state_store {
namespace {
constexpr uint8_t kVersion = 3;
constexpr uint16_t kSaveDelayMs = 900;
bool dirty = false;
uint32_t changedAt = 0;
}  // namespace

void begin(gauge_ui::State& state) {
  Preferences preferences;
  if (!preferences.begin("gauge-v1", true)) return;
  const uint8_t version = preferences.getUChar("version", 0);
  if (version >= 1 && version <= kVersion) {
    const uint16_t maximum = preferences.getUShort("rpm-max", state.rpmMax);
    if (rpm_scale::valid(maximum)) state.rpmMax = maximum;
    state.brightness = constrain(preferences.getUChar("brightness", state.brightness), 5, 100);
    state.backgroundIntensity =
        preferences.getUChar("bg-level", state.backgroundIntensity);
    if (version == 1) state.backgroundIntensity = state.backgroundIntensity * 160 / 255;
    state.backgroundIntensity = min<uint8_t>(state.backgroundIntensity, 100);
    state.demo = preferences.getBool("demo", state.demo);
    state.backgroundEnabled =
        preferences.getBool("background", state.backgroundEnabled);
    // Old saved preferences must not bring page fades back.
    state.smoothTransitions = false;
    state.fastDemo = preferences.getBool("fast-demo", state.fastDemo);
    state.theme = static_cast<gauge_ui::Theme>(preferences.getUChar("theme", 0) % design_options::kThemeCount);
    state.layout = static_cast<gauge_ui::Layout>(preferences.getUChar("layout", 0) % design_catalog::kLayoutCount);
    state.pattern = static_cast<design_catalog::Pattern>(preferences.getUChar("pattern", 0) % design_catalog::kPatternCount);
    state.warningColour = static_cast<gauge_ui::Colour>(preferences.getUChar("warn-colour", 0) % design_options::kColourCount);
    state.animationColour = static_cast<gauge_ui::Colour>(preferences.getUChar("anim-colour", 0) % design_options::kColourCount);
    state.logoColour = static_cast<gauge_ui::Colour>(preferences.getUChar("logo-colour", 5) % design_options::kColourCount);
  }
  preferences.end();
}

void markDirty() {
  dirty = true;
  changedAt = millis();
}

void tick(const gauge_ui::State& state, uint32_t now) {
  if (!dirty || now - changedAt < kSaveDelayMs) return;
  Preferences preferences;
  if (!preferences.begin("gauge-v1", false)) return;
  preferences.putUChar("version", kVersion);
  preferences.putUShort("rpm-max", state.rpmMax);
  preferences.putUChar("brightness", state.brightness);
  preferences.putUChar("bg-level", state.backgroundIntensity);
  preferences.putBool("demo", state.demo);
  preferences.putBool("background", state.backgroundEnabled);
  preferences.putBool("fast-demo", state.fastDemo);
  preferences.putUChar("theme", static_cast<uint8_t>(state.theme));
  preferences.putUChar("layout", static_cast<uint8_t>(state.layout));
  preferences.putUChar("pattern", static_cast<uint8_t>(state.pattern));
  preferences.putUChar("warn-colour", static_cast<uint8_t>(state.warningColour));
  preferences.putUChar("anim-colour", static_cast<uint8_t>(state.animationColour));
  preferences.putUChar("logo-colour", static_cast<uint8_t>(state.logoColour));
  preferences.end();
  dirty = false;
}
}  // namespace state_store
