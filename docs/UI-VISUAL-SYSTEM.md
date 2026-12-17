# Nova shared UI visual system

This launch polish is implemented in the shared LVGL firmware source, not as a
browser-only reinterpretation. It preserves all 13 dashboard layouts, all 21
background patterns and every existing setting.

## Direction

- **Dashboard:** one 34 px instrument header with a truthful source dot and
  `DEMO`/`MANUAL` label, centred layout name, quiet dark surface, accent keyline
  and a bordered 44 px Settings target. Layout content starts below it unchanged.
- **Settings:** a compact Nova/title hierarchy, outlined tabs instead of a
  large solid active fill, consistent dark 44 px rows, aligned 200 px values,
  and a 2 px lower safe area. Switch, slider, picker and persistence semantics
  are unchanged.
- **Startup:** the first-party angular Nova vector is rasterised locally into a
  237 x 54 one-bit alpha LVGL canvas. Its corrected optical bounds are N
  `0..36`, O `40..76`, V `78..118`, A `119..158`. A restrained selected-pattern field,
  brand rule, descriptive label and real 3.2-second progress indicator replace
  the generic font word. Held startup explicitly says it can be tapped for
  Settings.
- **Source context:** simulation is identified by the native app/window and the
  dashboard's `DEMO`/`MANUAL` state. Instrument layouts do not repeat a large
  disclaimer footer.

## Evidence contract

`tools/test_simulator.sh` renders Dashboard, Settings and Startup at native
480 x 320, verifies the Nova canvas and Settings hierarchy geometry, checks all
label intrinsic sizes, drives actual SDL/LVGL controls through a pattern picker,
RPM-scale change, Demo toggle and held-startup return, then repeats the complete
13-layout and 21-pattern catalogue and save/restart checks.

Generated before/after frames stay untracked in `build/interface-polish/`.
They are internal acceptance evidence, not a promoted website simulator.
