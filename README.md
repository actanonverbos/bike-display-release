# Nova bike display

Nova is a configurable auxiliary motorcycle display built around a 4-inch
ESP32-S3 touchscreen. This repository is the reviewed software candidate for the
display firmware, a local manual controller and offline synthetic-data tools.

Nova software will be completely free to use. There is no paid software tier.
The hardware may later become a product, but access to the released software is
not planned as a subscription or paid unlock.

> **Development status:** the interface and physical display firmware work. Nova
> is not yet connected to verified live data from a supported bike. There is no
> model-specific OBD-style, K-line or CAN mapping in this repository.

The factory instrument cluster remains installed, visible and authoritative.
Nova is an additional development display, not a replacement safety instrument.

## What you can use

| Area | Status | What that means |
|---|---|---|
| Display interface | Working | Dashboard, settings, startup and persistent preferences run on the target firmware. |
| Synthetic demo | Working | Manual RPM/speed inputs and offline fixtures exercise the UI without a vehicle. |
| Host checks | Working | UI catalogue, controller protocol and offline replay tests run without hardware. |
| Exact-bike connection | Not verified | Connector, electrical transport and useful live readings still need read-only capture on an exact bike. |
| Vehicle profiles | Not available | No bike, model year or market is claimed as supported. |
| Road-ready hardware | Not available | Protected power, final harness, enclosure sealing and environmental tests remain open. |

## Try it in five minutes

You need Python 3.10+ and a modern browser. No packages, accounts, vehicle or
display board are required for the local manual controller.

```sh
git clone https://github.com/actanonverbos/bike-display-release.git
cd bike-display-release
python3 -m http.server 8080 --bind 127.0.0.1
```

Open <http://127.0.0.1:8080/laptop-controller/>. Use the controls as synthetic
manual inputs. Leave the serial selector alone unless you are working with a
separately authorized bench display.

Run the offline examples in a second terminal:

```sh
python3 -m tools.safe_replay replay tools/safe_replay/fixtures/synthetic-notifications.jsonl
python3 -m tools.safe_replay bridge-preview tools/safe_replay/fixtures/synthetic-normalized.json
```

For the complete host and firmware setup, follow
[Getting started](docs/GETTING_STARTED.md).

## What “not mapped yet” means

The dashboard currently receives synthetic or manually injected values. A
screen labelled RPM, speed or coolant does not prove that the same reading can
be obtained from a particular motorcycle.

A vehicle profile will only be added after read-only exact-bike work establishes:

1. the connector pins and electrical transport;
2. the diagnostic or observed message path;
3. repeated raw responses correlated with an independent reference;
4. units, formulas, update rates and failure behaviour; and
5. explicit unavailable and stale-data handling.

Connector shape, an adjacent model or a candidate PID is not compatibility
evidence. See the [development roadmap](docs/ROADMAP.md).

## Follow development

When this repository opens publicly, use GitHub’s **Watch** menu at the top of
the page and select **Custom** to choose releases, issues and pull requests. Use
**Star** if you only want to bookmark the project.

- [Project roadmap](docs/ROADMAP.md)
- [Current release boundary](docs/PUBLIC-RELEASE-CHECKLIST.md)
- [Security and data handling](SECURITY.md)
- [Support and questions](SUPPORT.md)

The public release will be announced when the reviewed package and its licence
are available together.

## Open source foundations

Nova is built with established open source tools and libraries:

- [LVGL](https://lvgl.io/) `9.6.0` for the embedded interface;
- [Arduino core for ESP32](https://github.com/espressif/arduino-esp32) `3.2.0`;
- [Arduino CLI](https://arduino.github.io/arduino-cli/) `1.6.0` in CI;
- Python's standard library for offline replay and release tooling; and
- browser platform APIs for the dependency-free local controller.

Exact licences and binary notices will ship in the release manifest. The
isolated display-initialization sequence remains outside the public release
until its permission or replacement gate is resolved.

## Agentic development

Nova is developed agentically, primarily with Codex, under Isaac Cullinane's
direction and review. Coding agents follow the repository's safety boundaries,
update tests with behavior and distinguish compiled software from physical bike
evidence.

- [Instructions for Codex and other coding agents](AGENTS.md)
- [How agentic development is used](docs/AGENTIC_DEVELOPMENT.md)

## Supported development target

- Board: LCDWIKI ES3C40P N16R8 / ESP32-S3
- Display: ST7796S, 480 × 320 landscape
- Touch: FT6336U
- Arduino ESP32 core: `3.2.0`
- LVGL: `9.6.0`
- Arduino CLI in CI: `1.6.0`

Hardware flashing and vehicle connection are outside the public quick start.
The repository deliberately contains no upload command.

## Licence and contributions

No first-party software licence has been granted yet. Default copyright applies
until the release gate in [LICENSE-DECISION.md](LICENSE-DECISION.md) is resolved.
Do not redistribute or treat this private candidate as open source yet.

The release will be completely free software that people can use and fork under
the selected licence. Development remains creator-led: issues can be useful
without creating an obligation to accept unsolicited pull requests. Read
[CONTRIBUTING.md](CONTRIBUTING.md) before opening anything.
