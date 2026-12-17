#pragma once
#include <stdint.h>
namespace design_catalog {
// Website /design ids; retained numeric 0/1 migrate Track/Street preferences.
enum class Layout : uint8_t {
  RaceBar, RoadFocus, ApexDial, RampTacho, TwinSweep, StereoStrip,
  Performance, Dial, History, Overview, MatrixSpeed, AmberConsole, VectorHud
};
enum class Pattern : uint8_t {
  Matrix, Spectrum, Rain, Stereo, Scope, DigitalDeck, Disc, NightDrive,
  Ignition, Stars, Grid, Radar, City, Lattice, Tape, Vortex, Cassette,
  Laser, Orbit, Spark, Shutter
};
constexpr uint8_t kLayoutCount = 13;
constexpr uint8_t kPatternCount = 21;
constexpr const char* layoutName(Layout layout) {
  constexpr const char* names[] = {"Race Bar", "Road Focus", "Apex Dial", "Ramp Tacho",
      "Twin Sweep", "Stereo Strip", "Performance", "Dial", "History", "Overview",
      "Matrix Speed", "Amber Console", "Vector HUD"};
  return names[static_cast<uint8_t>(layout) % kLayoutCount];
}
constexpr const char* layoutId(Layout layout) {
  constexpr const char* names[] = {"RACE-BAR", "ROAD-FOCUS", "APEX-DIAL", "RAMP-TACHO",
      "TWIN-SWEEP", "STEREO-STRIP", "TACH", "DIAL", "GRAPH", "TELEMETRY",
      "MATRIX-SPEED", "AMBER-CONSOLE", "VECTOR-HUD"};
  return names[static_cast<uint8_t>(layout) % kLayoutCount];
}
constexpr const char* patternName(Pattern pattern) {
  constexpr const char* names[] = {"Matrix", "Spectrum", "Code Rain", "Stereo",
      "Oscilloscope", "Digital Deck", "Disc Spin", "Night Drive", "Star Ignition",
      "Starfield", "Neon Grid", "Radar", "City Lights", "Pulse Lattice", "Tape Drift",
      "Hyperdrive", "Tape Machine", "Laser Disc", "Solar Orbit", "Particle Drive", "Digital Shutter"};
  return names[static_cast<uint8_t>(pattern) % kPatternCount];
}
constexpr const char* patternId(Pattern pattern) {
  constexpr const char* names[] = {"SCAN", "WAVE", "RAIN", "STEREO", "SCOPE", "WORDMARK",
      "CORE", "TUNNEL", "SHIELD", "STARS", "GRID", "RADAR", "CITY", "LATTICE",
      "TAPE", "VORTEX", "CASSETTE", "LASER", "ORBIT", "SPARK", "SHUTTER"};
  return names[static_cast<uint8_t>(pattern) % kPatternCount];
}
}  // namespace design_catalog
