# Thirteen-layout alignment audit

Baseline: `e30ce85cc4da9a6f0ae8ecf696978b172b87c194`.

Every layout was inspected without a background at 4,860/9,000 RPM, 42 km/h
and 64% throttle, then at 20,000/20,000 RPM, 240 km/h and 100% throttle.

| Layout | Review result |
|---|---|
| Race Bar | Centred the RPM/speed units, removed the redundant simulation footer and lowered the three equal secondary cards into the freed space. |
| Road Focus | Main speed, side cards, RPM bar and lower metrics remained contained and aligned. |
| Apex Dial | Arc labels, three side cards and lower speed/load groups retain balanced safe areas. |
| Ramp Tacho | RPM/speed columns and lower three-card family already shared consistent baselines. |
| Twin Sweep | Both dials and lower cards remained symmetrical at both maxima. |
| Stereo Strip | RPM/speed headers, bar ticks, cards and spectrum baseline remained consistent. |
| Performance | Centred the previously detached RPM unit under the primary number. |
| Dial | Arc, embedded speed and right-side cards remained contained at maximum values. |
| History | Added a 6 px left safe area to y-axis labels; graph and summary row remain contained. |
| Overview | Two-column cards and final three-cell row passed maximum-width containment. |
| Matrix Speed | Retained HUD geometry; regularised the shared bottom telemetry row. |
| Amber Console | Retained scanline typography; regularised the shared bottom telemetry row. |
| Vector HUD | Retained vector marks; regularised the shared bottom telemetry row. |

Across all layouts, the header status slot was widened so `MANUAL` cannot clip,
and the layout name moved from an off-centre 300 px region to a panel-centred
240 px region. The launch polish pass then added a compact source dot, dark
header surface and accent keyline without moving any dashboard content.
Before/after frames are reproducible with the deterministic capture command in
`docs/MAC-SIMULATOR.md`; generated evidence stays untracked under
`build/alignment-audit/`.

The automated contract measures each label's intrinsic LVGL font width and
height as well as its allocated bounds. This catches clipped five-digit RPM and
three-digit speed strings that a bounds-only check would miss.
