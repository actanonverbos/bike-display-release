# Native dashboard layout rules

These rules describe the shared 480 x 320 LVGL dashboard rendered by both the
ES3C40P firmware and the internal Mac simulator. They are constraints for
maintaining the current visual families, not a redesign brief.

## Panel and header

- Design and review at native 480 x 320 pixels. Integer zoom is presentation
  only; it must never change layout geometry.
- Keep readable content at least 6 px from panel edges. Full-bleed backgrounds,
  charts, rules and intentional HUD marks are the only edge exceptions.
- Reserve y=0..33 for the shared header. Status is x=26, y=9 with a 93 px slot
  after the 6 px source dot;
  the layout title is centred at x=120, y=9 in a 240 px slot; the Settings target
  remains x=428..471. All header text shares one baseline.
- Status must describe the source truthfully: `DEMO` for the generated loop and
  `MANUAL` for fixed/controller input. Neither label implies live telemetry.
- Show source context once in the shared header. Do not repeat simulation or
  manual-input disclaimers inside an instrument's primary reading area.

## Readings and units

- A unit below a primary number is centred to that number's allocated bounds.
  Table/card units remain right-aligned within their own cell.
- Reading, title and unit bounds must not intersect. Decorative artwork may sit
  behind readings but cannot reduce their contrast or safe area.
- Validate every layout at 4,860/9,000 RPM and 42 km/h, then at 20,000/20,000 RPM
  and 240 km/h. The maximum state is a containment test, not a capability claim.
- Warning colour begins only beyond the configured RPM threshold. It must not
  change tick, label or value alignment.

## Families

- Bar layouts keep tick baselines common and centre value/unit pairs within the
  RPM and speed columns.
- Dial layouts keep labels inside the arc and balance their paired secondary
  values without crossing the lower 8 px safe area.
- Card layouts use consistent internal title, value and unit baselines; sibling
  cards retain equal vertical sizes and gutters.
- Race Bar places its three secondary cards on one y=232 native baseline and
  retains 36 px below the card row; it has no redundant footer band.
- History reserves a 6 px left safe area for y-axis labels and keeps its bottom
  summary row inside the panel.
- Matrix Speed, Amber Console and Vector HUD share one bottom telemetry grid:
  RPM at x=18/81, coolant at x=285 with its unit at x=353, and voltage at x=378
  with its unit ending at x=471. Sibling label bounds never overlap.

## Controls

- Settings rows remain 44 px high and primary touch targets at least 44 x 44 px,
  with the existing expanded hit areas retained for switches and sliders.
- Settings uses a two-line Nova/title app bar, outlined active tabs and five-row
  panels ending at y=318 so controls retain a 2 px lower safe area.
- Page changes remain instant. Disabled endpoints stay visibly disabled.
- A control may change only its matching firmware setting; layout and pattern
  selection must not silently alter theme, replay startup or imply persistence
  before the 900 ms save debounce completes.

Run `tools/test_simulator.sh` to verify the complete catalogue, both value
extremes, intrinsic text dimensions, header geometry, edge containment,
centred primary units, retro-row non-overlap, deterministic rendering, touch
transitions and persistence.
