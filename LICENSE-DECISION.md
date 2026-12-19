# First-party licence decision gate

No licence is granted for first-party files in this staging repository yet.
Default copyright applies until the rights holder deliberately selects and adds a
licence. This private repository is therefore a review candidate, not a public
open-source release.

## Proposed options

1. **Apache License 2.0** — proposed default if the goal is free customization
   with an express patent grant and preservation of notices. It is longer and
   requires a deliberate copyright/NOTICE review.
2. **MIT License** — simpler permissive option, consistent with LVGL's core
   licence, but without Apache 2.0's express patent language.

Do not apply either option to files whose ownership or source provenance is not
confirmed. The final choice must cover only first-party work and preserve all
third-party licence obligations.

## Release gate

Before public visibility:

- confirm the rights holder and copyright notice;
- confirm the website-derived design geometry is first-party and licensable;
- verify the licensed replacement display initialization on the physical panel;
- choose Apache-2.0 or MIT and add the exact canonical licence text;
- rerun the sanitized-file manifest and fresh-clone checks.
