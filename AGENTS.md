# Nova agent instructions

## Mission

Maintain a safe, buildable auxiliary motorcycle display. The current target is
the LCDWIKI ES3C40P N16R8 with ESP32-S3, ST7796S display and FT6336U touch.
Nova does not replace the factory cluster.

This project is developed agentically, primarily with Codex, under human
direction. An agent may implement and verify scoped software changes. It may not
turn an assumption, a synthetic fixture or a successful compile into evidence
of vehicle compatibility.

## Read before editing

1. Read `README.md`, `docs/ROADMAP.md` and `docs/GETTING_STARTED.md`.
2. Read `SECURITY.md` before touching transports, recordings or connection code.
3. Check `docs/PUBLIC-RELEASE-CHECKLIST.md` before changing release contents.
4. Inspect the nearest tests and preserve the existing architecture boundaries.

## Safety and evidence rules

- Keep all vehicle functions read-only and disabled by default.
- Never add ECU writes, coding, clearing, security access, actuator commands,
  flashing or tuning behavior.
- Never infer support from connector shape, a related bike, a candidate PID or a
  synthetic dashboard label.
- Do not convert missing, invalid, unsupported or stale measurements to zero.
- Keep the factory dashboard installed, visible and authoritative.
- Do not add private captures, identifiers, credentials, secrets or `.env` files.
- Do not add firmware upload or vehicle connection instructions to the public
  quick start without explicit human authorization and physical acceptance.

Use exact evidence labels: implemented, unit tested, compiled, flashed, bench
tested, exact-bike tested and commercially validated are different states.

## Architecture boundaries

- `firmware/` owns the embedded display application and native interface.
- `laptop-controller/` owns local manual and synthetic browser controls.
- `tools/safe_replay/` owns offline parsing, normalization and replay fixtures.
- Providers, transport, diagnostics, decoding, profiles and rendering remain
  separate modules.
- Vehicle profiles must be declarative, versioned and backed by repeatable
  exact-model, year and market evidence.
- The Mac simulator and private engineering evidence are internal development
  tools and are not part of the public release surface.

## Working method

1. Reproduce or state the exact requested behavior.
2. Make the smallest coherent change and update tests with it.
3. Run `bash tools/test_host.sh`.
4. Run `python3 tools/check_release.py`.
5. Compile firmware with the pinned workflow when embedded source changes.
6. Run `git diff --check` and verify the required `.gitignore` entries.
7. Report the last verified boundary and the next physical or hosted gate.

Do not weaken checks to make a change pass. Keep source files under 400 lines,
keep lint and compiler output warning-free, and preserve the CI workflow.

## Git and release behavior

- Work on a `codex/` feature branch unless directed otherwise.
- Preserve unrelated work and never rewrite shared history.
- Do not merge, publish, deploy, flash hardware or make the repository public
  without explicit authorization.
- Never commit generated builds, private captures, `.env` files or credentials.
- The software is free and open source under the MIT License. Preserve `LICENSE`,
  `NOTICE`, the separately licensed Adafruit file and all third-party notices.

See `docs/AGENTIC_DEVELOPMENT.md` for the public explanation of this workflow.
