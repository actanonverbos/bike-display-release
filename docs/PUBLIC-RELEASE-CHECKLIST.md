# Public release checklist

This file records the boundary between the open-source repository and later
hardware or vehicle claims. Local or hosted tests do not complete physical or
vehicle validation by themselves.

## Source and rights

- [x] Confirm the first-party rights holder and copyright notice.
- [x] Select Apache-2.0 and add the canonical licence text.
- [x] Replace the LCDWIKI-derived sequence with a traceable MIT implementation.
- [x] Recheck third-party notices against the exact source tree.
- [ ] Generate a component-level SBOM/notices before distributing binaries.

## Public repository

- [x] Fresh, sanitized history with no original private project history.
- [x] README explains the synthetic/live-data boundary.
- [x] New-user setup works without a vehicle or physical board.
- [x] CI checks host software, release hygiene and firmware compilation.
- [x] Issue templates distinguish bugs, documentation and compatibility evidence.
- [x] `AGENTS.md` gives Codex and other coding agents the safety, architecture,
  verification and release boundaries required to work in the repository.
- [x] Fresh-clone host and release-hygiene verification on the proposed public tree.
- [x] Repository description and homepage set; visibility changes after merge.

## Product evidence

- [ ] Licensed replacement initialization exercised on the physical ES3C40P.
- [ ] Exact-bike connector and electrical transport verified.
- [ ] Useful readings captured and correlated with an independent reference.
- [ ] Versioned vehicle profile passes stale/disconnected tests.
- [ ] Protected power and interface hardware passes bench fault tests.
- [ ] Enclosure, mounting and environmental acceptance completed.

The repository may open before the product evidence section is complete, but it
must continue to describe those items as unverified and must not publish a
supported-bike list without the underlying evidence.
