#include <Arduino.h>
#include <lvgl.h>

#include "gauge_ui.h"
#include "startup_ui.h"

#include <SDL2/SDL.h>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iostream>
#include <string>

namespace {
uint32_t windowId = 0;
struct Options {
  int zoom = 2, layout = -1, pattern = -1, rpm = -1, speed = -1, throttle = -1;
  int theme = -1, brightness = -1, rpmMax = -1, demo = -1;
  int background = -1;
  bool capture = false, deterministic = false, dashboard = false, settings = false;
  bool hold = false, selfTest = false, geometry = false;
  std::string output = "nova-simulator.ppm";
};
int integer(const char* text) {
  char* end = nullptr; const long value = std::strtol(text, &end, 10);
  if (!text[0] || !end || *end || value < -1 || value > 30000) std::exit(2);
  return static_cast<int>(value);
}
Options parse(int argc, char** argv) {
  Options o;
  for (int i = 1; i < argc; ++i) {
    const std::string a = argv[i];
    auto number = [&](int& target) { if (++i >= argc) std::exit(2); target = integer(argv[i]); };
    if (a == "--zoom") number(o.zoom);
    else if (a == "--layout") number(o.layout);
    else if (a == "--pattern") number(o.pattern);
    else if (a == "--rpm") number(o.rpm);
    else if (a == "--speed") number(o.speed);
    else if (a == "--throttle") number(o.throttle);
    else if (a == "--rpm-max") number(o.rpmMax);
    else if (a == "--theme") number(o.theme);
    else if (a == "--brightness") number(o.brightness);
    else if (a == "--demo") o.demo = 1;
    else if (a == "--no-demo") o.demo = 0;
    else if (a == "--background") o.background = 1;
    else if (a == "--no-background") o.background = 0;
    else if (a == "--dashboard") o.dashboard = true;
    else if (a == "--settings") o.settings = true;
    else if (a == "--hold-startup") o.hold = true;
    else if (a == "--self-test") o.selfTest = o.deterministic = true;
    else if (a == "--geometry") o.geometry = true;
    else if (a == "--screenshot") { o.capture = o.deterministic = true; if (++i >= argc) std::exit(2); o.output = argv[i]; }
    else if (a == "--deterministic") o.deterministic = true;
    else if (a == "--help") {
      std::cout << "Nova simulator: --zoom N --dashboard --settings --hold-startup --layout 0..12 "
                   "--pattern 0..20 --theme 0..5 --rpm N --rpm-max N --speed N --throttle N "
                   "--brightness N --demo --no-demo --background --no-background "
                   "--screenshot FILE.ppm --deterministic\n";
      std::exit(0);
    } else { std::cerr << "Unknown option: " << a << '\n'; std::exit(2); }
  }
  if (o.zoom < 1 || o.zoom > 6 || o.layout >= 13 || o.pattern >= 21 ||
      o.theme >= 6 || o.rpm > 30000 || o.speed > 255 || o.throttle > 100 ||
      (o.rpmMax != -1 && (o.rpmMax < 4000 || o.rpmMax > 20000 || o.rpmMax % 500)) ||
      (o.brightness != -1 && (o.brightness < 5 || o.brightness > 100))) std::exit(2);
  if (o.selfTest) o.zoom = 1;
  return o;
}
bool savePpm(const std::string& path) {
  lv_refr_now(nullptr);
  lv_draw_buf_t* shot = lv_snapshot_take(lv_screen_active(), LV_COLOR_FORMAT_RGB565);
  if (!shot) return false;
  std::ofstream out(path, std::ios::binary);
  out << "P6\n480 320\n255\n";
  for (int y = 0; y < 320; ++y) {
    const auto* row = reinterpret_cast<const uint16_t*>(shot->data + y * shot->header.stride);
    for (int x = 0; x < 480; ++x) {
      const uint16_t p = row[x];
      const char rgb[] = {static_cast<char>(((p >> 11) & 31) * 255 / 31),
                          static_cast<char>(((p >> 5) & 63) * 255 / 63),
                          static_cast<char>((p & 31) * 255 / 31)};
      out.write(rgb, 3);
    }
  }
  lv_draw_buf_destroy(shot);
  return out.good();
}
void geometry(lv_obj_t* object, int depth = 0) {
  lv_area_t area; lv_obj_get_coords(object, &area);
  if (lv_obj_check_type(object, &lv_canvas_class)) {
    std::cout << "CANVAS\t" << depth << '\t' << area.x1 << '\t' << area.y1 << '\t'
              << lv_area_get_width(&area) << '\t' << lv_area_get_height(&area) << '\n';
  }
  if (lv_obj_check_type(object, &lv_label_class)) {
    const char* text = lv_label_get_text(object);
    lv_point_t intrinsic;
    lv_text_get_size(&intrinsic, text, lv_obj_get_style_text_font(object, LV_PART_MAIN),
                     lv_obj_get_style_text_letter_space(object, LV_PART_MAIN),
                     lv_obj_get_style_text_line_space(object, LV_PART_MAIN),
                     LV_COORD_MAX, LV_TEXT_FLAG_NONE);
    std::cout << "LABEL\t" << depth << '\t' << area.x1 << '\t' << area.y1 << '\t'
              << lv_area_get_width(&area) << '\t' << lv_area_get_height(&area) << '\t'
              << intrinsic.x << '\t' << intrinsic.y << '\t' << text << '\n';
  }
  const uint32_t count = lv_obj_get_child_count(object);
  for (uint32_t i = 0; i < count; ++i) geometry(lv_obj_get_child(object, i), depth + 1);
}
void frame() {
  nova_sim_clock::advance(10); gauge_ui::tick(); lv_timer_handler();
}
void click(int x, int y) {
  SDL_Event event{};
  event.type = SDL_MOUSEMOTION; event.motion.windowID = windowId;
  event.motion.x = x; event.motion.y = y;
  SDL_PushEvent(&event); frame();
  event = {}; event.type = SDL_MOUSEBUTTONDOWN; event.button.button = SDL_BUTTON_LEFT;
  event.button.windowID = windowId; event.button.x = x; event.button.y = y;
  SDL_PushEvent(&event); frame(); frame();
  event.type = SDL_MOUSEBUTTONUP; SDL_PushEvent(&event); frame(); frame();
}
int selfTest() {
  gauge_ui::showDashboard(); frame(); click(450, 16);
  if (std::string(gauge_ui::pageName()) != "SETTINGS") return 10;
  const auto rpmBefore=gauge_ui::state().rpmMax;click(432,298);
  if(gauge_ui::state().rpmMax!=rpmBefore+500)return 14;
  click(184,70);const auto patternBefore=gauge_ui::state().pattern;
  click(350,112);click(350,82);
  if(gauge_ui::state().pattern==patternBefore)return 15;
  click(421, 64); const bool demoBefore = gauge_ui::state().demo; click(411, 108);
  if (gauge_ui::state().demo == demoBefore) return 11;
  click(303, 64); click(240, 212);
  if (!startup_ui::holding() || std::string(gauge_ui::pageName()) != "STARTUP") return 12;
  click(240, 160);
  if (std::string(gauge_ui::pageName()) != "SETTINGS") return 13;
  std::cout << "LVGL input self-test passed: settings, demo toggle, hold and return\n";
  return 0;
}
}

int main(int argc, char** argv) {
  const Options options = parse(argc, argv);
  nova_sim_clock::useRealtime(!options.deterministic);
  lv_init();
  lv_display_t* display = lv_sdl_window_create(480, 320);
  if (!display) return 1;
  lv_sdl_window_set_zoom(display, static_cast<float>(options.zoom));
  lv_sdl_window_set_resizeable(display, false);
  lv_sdl_window_set_title(display, "NOVA — SIMULATION (no vehicle connection)");
  windowId = SDL_GetWindowID(lv_sdl_window_get_window(display));
  lv_sdl_mouse_create();
  if (options.deterministic) lv_tick_set_cb(nova_sim_clock::millis);

  gauge_ui::begin();
  if (options.demo != -1) gauge_ui::setDemo(options.demo);
  if (options.layout != -1) gauge_ui::setLayout(static_cast<design_catalog::Layout>(options.layout));
  if (options.pattern != -1) gauge_ui::setPattern(static_cast<design_catalog::Pattern>(options.pattern));
  if (options.theme != -1) gauge_ui::setTheme(static_cast<gauge_ui::Theme>(options.theme));
  if (options.rpmMax != -1) gauge_ui::setRpmMax(options.rpmMax);
  if (options.brightness != -1) gauge_ui::setBrightness(options.brightness);
  if (options.background != -1) gauge_ui::setBackgroundEnabled(options.background);
  if (options.rpm != -1 || options.speed != -1) gauge_ui::setDemo(false);
  if (options.rpm != -1) gauge_ui::setRpm(options.rpm);
  if (options.speed != -1) gauge_ui::setSpeed(options.speed);
  if (options.throttle != -1) gauge_ui::state().throttle = options.throttle;
  if (options.hold) gauge_ui::holdStartup();
  else if (options.settings) gauge_ui::showSettings();
  else if (options.dashboard || options.capture) gauge_ui::showDashboard();

  if (options.selfTest) return selfTest();

  if (options.capture) {
    for (int i = 0; i < 40; ++i) {
      nova_sim_clock::advance(25); gauge_ui::tick(); lv_timer_handler();
    }
    if (options.geometry) geometry(lv_screen_active());
    if (!savePpm(options.output)) return 1;
    std::cout << "Wrote native 480x320 screenshot " << options.output << '\n';
    return 0;
  }
  std::cout << "NOVA SIMULATION — mouse/touch uses the real LVGL UI; no transports opened.\n";
  while (true) { gauge_ui::tick(); lv_timer_handler(); SDL_Delay(5); }
}
