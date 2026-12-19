# Public release checklist

This file is the visible gate between the private candidate and a public GitHub
repository. Local or hosted tests do not complete legal, physical or vehicle
validation by themselves.

## Source and rights

- [ ] Confirm the first-party rights holder and copyright notice.
- [ ] Select and add the canonical Apache-2.0 or MIT licence text.
- [ ] Resolve or replace the isolated LCDWIKI panel initialization sequence.
- [ ] Recheck third-party notices against the exact published tree.
- [ ] Generate a component-level SBOM/notices before distributing binaries.

## Public repository

- [x] Fresh, sanitized history with no original private project history.
- [x] README explains the synthetic/live-data boundary.
- [x] New-user setup works without a vehicle or physical board.
- [x] CI checks host software, release hygiene and firmware compilation.
- [x] Issue templates distinguish bugs, documentation and compatibility evidence.
- [x] `AGENTS.md` gives Codex and other coding agents the safety, architecture,
  verification and release boundaries required to work in the repository.
- [x] Fresh-clone verification at the exact proposed public commit.
- [ ] Confirm repository description, homepage and public visibility together.

## Product evidence

- [ ] Exact-bike connector and electrical transport verified.
- [ ] Useful readings captured and correlated with an independent reference.
- [ ] Versioned vehicle profile passes stale/disconnected tests.
- [ ] Protected power and interface hardware passes bench fault tests.
- [ ] Enclosure, mounting and environmental acceptance completed.

The repository may open before the product evidence section is complete, but it
must continue to describe those items as unverified and must not publish a
supported-bike list without the underlying evidence.
