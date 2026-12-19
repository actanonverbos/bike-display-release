# Agentic development

Nova is built through agentic development, primarily using Codex, with Isaac
Cullinane directing the product, reviewing changes and deciding what ships.

The coding agent helps inspect the codebase, implement scoped changes, update
tests, run reproducible checks and prepare reviewable commits. It does not make
vehicle compatibility true by writing a mapping or generating a convincing
dashboard. Exact-bike claims still require physical, repeatable evidence.

## How an agent should work here

- Read `AGENTS.md` before editing.
- Keep synthetic data clearly separate from vehicle data.
- Preserve the read-only safety boundary.
- Update tests in the same change as behavior.
- Run the host, release-hygiene and relevant firmware checks.
- State what was compiled, what was physically tested and what remains open.
- Leave publishing, hardware flashing and vehicle access to explicit human
  decisions.

This approach makes the development process faster without hiding uncertainty.
The repository records the instructions, checks and evidence boundaries that an
agent must follow.
