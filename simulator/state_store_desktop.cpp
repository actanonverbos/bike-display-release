#include "state_store.h"

#include "gauge_ui.h"
#include "rpm_scale.h"

#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <string>

namespace state_store {
namespace {
bool dirty = false;
uint32_t changedAt = 0;
std::filesystem::path path() {
  if (const char* configured = std::getenv("NOVA_SIM_SETTINGS")) return configured;
  const char* home = std::getenv("HOME");
  return std::filesystem::path(home ? home : ".") /
      "Library/Application Support/NovaGaugeSimulator/settings.txt";
}
void assign(gauge_ui::State& s, const std::string& key, int value) {
  if (key == "brightness") s.brightness = constrain(value, 5, 100);
  else if (key == "backgroundIntensity") s.backgroundIntensity = constrain(value, 0, 100);
  else if (key == "rpmMax" && rpm_scale::valid(value)) s.rpmMax = value;
  else if (key == "demo") s.demo = value;
  else if (key == "backgroundEnabled") s.backgroundEnabled = value;
  else if (key == "fastDemo") s.fastDemo = value;
  else if (key == "theme" && value >= 0)
    s.theme = static_cast<gauge_ui::Theme>(value % design_options::kThemeCount);
  else if (key == "layout" && value >= 0)
    s.layout = static_cast<gauge_ui::Layout>(value % design_catalog::kLayoutCount);
  else if (key == "pattern" && value >= 0)
    s.pattern = static_cast<design_catalog::Pattern>(value % design_catalog::kPatternCount);
  else if (key == "warningColour" && value >= 0)
    s.warningColour = static_cast<gauge_ui::Colour>(value % design_options::kColourCount);
  else if (key == "animationColour" && value >= 0)
    s.animationColour = static_cast<gauge_ui::Colour>(value % design_options::kColourCount);
  else if (key == "logoColour" && value >= 0)
    s.logoColour = static_cast<gauge_ui::Colour>(value % design_options::kColourCount);
}
}
void begin(gauge_ui::State& state) {
  std::ifstream input(path()); std::string key; int value;
  while (input >> key >> value) assign(state, key, value);
}
void markDirty() { dirty = true; changedAt = millis(); }
void tick(const gauge_ui::State& s, uint32_t now) {
  if (!dirty || now - changedAt < 900) return;
  const auto file = path(); std::error_code error;
  std::filesystem::create_directories(file.parent_path(), error);
  if (error) return;
  std::ofstream out(file, std::ios::trunc);
  out << "brightness " << +s.brightness << "\nbackgroundIntensity " << +s.backgroundIntensity
      << "\nrpmMax " << s.rpmMax << "\ndemo " << s.demo
      << "\nbackgroundEnabled " << s.backgroundEnabled << "\nfastDemo " << s.fastDemo
      << "\ntheme " << +static_cast<uint8_t>(s.theme)
      << "\nlayout " << +static_cast<uint8_t>(s.layout)
      << "\npattern " << +static_cast<uint8_t>(s.pattern)
      << "\nwarningColour " << +static_cast<uint8_t>(s.warningColour)
      << "\nanimationColour " << +static_cast<uint8_t>(s.animationColour)
      << "\nlogoColour " << +static_cast<uint8_t>(s.logoColour) << '\n';
  out.flush();
  if (out.good()) dirty = false;
}
}
