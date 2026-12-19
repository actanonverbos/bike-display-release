# Nova open-source bike display

Nova is free, open-source software for building a customizable auxiliary
motorcycle or scooter display on an ESP32-S3. It includes the display firmware,
a local manual controller and offline synthetic-data tools.

The project is intended as a practical starting point for people using Codex or
another agentic coding tool to build their own display, interface or embedded
hardware project. The software can be used, modified and redistributed under
the Apache License 2.0. There is no paid software tier.

> **Development status:** the interface is implemented and the firmware
> compiles. Nova is not connected to verified live data from a supported bike.
> There is no model-specific OBD-style, K-line or CAN mapping in this repository.

The factory instrument cluster remains installed, visible and authoritative.
Nova is an additional development display, not a replacement safety instrument.

## What you can use

| Area | Status | What that means |
|---|---|---|
| Display interface | Implemented | Dashboard, settings, startup and persistent preferences are in the target firmware. |
| Synthetic demo | Working | Manual RPM/speed inputs and offline fixtures exercise the UI without a vehicle. |
| Host checks | Working | UI catalogue, controller protocol and offline replay tests run without hardware. |
| Physical display | Recheck required | The replacement licensed ST7796S initialization compiles but has not yet been exercised on the ES3C40P. |
| Exact-bike connection | Not verified | Connector, electrical transport and useful live readings still need read-only capture on an exact bike. |
| Vehicle profiles | Not available | No bike, model year or market is claimed as supported. |
| Road-ready hardware | Not available | Protected power, final harness, enclosure sealing and environmental tests remain open. |

## Try it in five minutes

You need Python 3.10+ and a modern browser. No packages, accounts, vehicle or
display board are required to view the local manual controller.

```sh
git clone https://github.com/actanonverbos/bike-display-release.git
cd bike-display-release
python3 -m http.server 8080 --bind 127.0.0.1
```

Open <http://127.0.0.1:8080/laptop-controller/>. The controls are synthetic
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

Use GitHub’s **Watch** menu and select **Custom** to follow releases, issues and
pull requests. Use **Star** if you only want to bookmark the project.

- [Nova project site](https://scooter-display-platform.vercel.app/)
- [Project roadmap](docs/ROADMAP.md)
- [Current release boundary](docs/PUBLIC-RELEASE-CHECKLIST.md)
- [Security and data handling](SECURITY.md)
- [Support and questions](SUPPORT.md)

## Open-source foundations

Nova is built with established open-source tools and libraries:

- [LVGL](https://lvgl.io/) `9.6.0` for the embedded interface;
- [Arduino core for ESP32](https://github.com/espressif/arduino-esp32) `3.2.0`;
- [Arduino CLI](https://arduino.github.io/arduino-cli/) `1.6.0` in CI;
- Adafruit's MIT-licensed ST7796S initialization as the basis of the panel port;
- Python's standard library for offline replay and release tooling; and
- browser platform APIs for the dependency-free local controller.

See [licence scope](LICENSE-DECISION.md) and
[third-party notices](THIRD_PARTY_NOTICES.md).

## Agentic development

Nova is developed agentically, primarily with Codex, under Isaac Cullinane's
direction and review. Coding agents follow the repository's safety boundaries,
update tests with behaviour and distinguish compiled software from physical
bike evidence.

- [Instructions for Codex and other coding agents](AGENTS.md)
- [How agentic development is used](docs/AGENTIC_DEVELOPMENT.md)

## Supported development target

- Board: LCDWIKI ES3C40P N16R8 / ESP32-S3
- Display: ST7796S, 480 × 320 landscape
- Touch: FT6336U
- Arduino ESP32 core: `3.2.0`
- LVGL: `9.6.0`
- Arduino CLI in CI: `1.6.0`

LCDWIKI is the development-board manufacturer. Nova is independent and is not
affiliated with or endorsed by LCDWIKI. Hardware flashing and vehicle connection
are outside the public quick start. The repository contains no upload command.

## Free software and commercial products

The Nova software is free and open source. The project may separately offer a
detailed build guide, affiliate links to suitable components, or a tested
plug-and-play hardware unit. Those offers would charge for documentation,
sourcing, assembly, validation or support, not for access to the software.

Development is creator-led. Forking and lawful reuse are welcome, but
unsolicited pull requests are not currently accepted. See
[contributing](CONTRIBUTING.md).
