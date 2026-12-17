#include <Arduino.h>

#include <SDL2/SDL.h>

namespace nova_sim_clock {
namespace { uint64_t simulatedMs = 0; bool realtime = true; }
uint32_t millis() { return realtime ? SDL_GetTicks() : static_cast<uint32_t>(simulatedMs); }
uint32_t micros() { return millis() * 1000U; }
void advance(uint32_t milliseconds) { simulatedMs += milliseconds; }
void useRealtime(bool enabled) { realtime = enabled; if (!enabled) simulatedMs = 0; }
}
