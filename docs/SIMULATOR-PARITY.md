# Simulator parity matrix

Baseline: sanitized release commit `0e81eceb701d84e97db7f7b69e7f7ca99da45baf`.

| Surface | Shared implementation | Desktop verification | Physical boundary |
|---|---|---|---|
| 13 dashboard layouts | `dashboard_layouts.cpp`, `dashboard_widgets.cpp` | all 13 rendered at 480 x 320 | panel observation remains separate |
| 21 background patterns | `matrix_field.cpp`, pattern/radar modules | all 21 rendered deterministically | bus timing and optical motion not simulated |
| Four settings tabs and pickers | `settings_ui.cpp`, `settings_controls.cpp` | real LVGL mouse/touch event path | capacitance/gloves/rain not simulated |
| Startup/hold/replay | `startup_ui.cpp`, `gauge_ui.cpp` | same timers and state transitions | sanitized Nova mark differs from private installed asset |
| RPM/speed/demo controls | `gauge_ui.cpp` setters and refresh path | deterministic CLI fixtures plus interactive UI | no live vehicle input is opened |
| Unavailable/stale data | current firmware state model | no fabricated live transport; simulation is labelled | explicit stale/unavailable telemetry model is not yet implemented in firmware |
| Preferences | same `State` schema, validation and 900 ms dirty/tick debounce | isolated save/restart comparison | ESP Preferences storage medium differs |

The simulator deliberately does not compile `display_port.cpp`,
`st7796_panel.cpp`, `serial_control.cpp`, `state_store.cpp` or the Arduino entry
point. Those are replaced only at their public contracts. All visible UI,
catalogue, drawing, settings and state-transition modules are shared.

## Executed evidence

- Complete deterministic catalogue render: 13 layouts and 21 patterns, each
  checked as a native 480 x 320 RGB image.
- Repeated fixture capture: byte-identical output.
- SDL mouse through LVGL: dashboard Settings target, Demo toggle, Hold startup
  and tap-to-return all produced the expected state transitions.
- Persistence: layout 12, theme 3 and brightness 66 saved after the same 900 ms
  debounce as hardware, then reproduced an identical framebuffer after restart.
- Private current-device oracle: the controlled Performance state described in
  `MAC-SIMULATOR.md` matched the recorded board framebuffer pixel-for-pixel.
- Shared host/controller/protocol tests, release hygiene and the pinned ESP32-S3
  firmware compile passed after the simulator and `MANUAL` label change.

The one shared UI change is deliberate: the header now says `MANUAL` whenever
Demo Loop is off instead of incorrectly retaining `DEMO`. This does not create a
live-data or freshness model. A future transport must add explicit fresh,
stale and unavailable semantics before any live-data claim.
