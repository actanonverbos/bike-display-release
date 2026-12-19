"""Release hygiene checks requiring only Python's standard library."""

import re
import subprocess
from pathlib import Path


ROOT = Path(__file__).resolve().parents[1]
REQUIRED_IGNORES = {
    ".env",
    ".env.*",
    "node_modules/",
    "dist/",
    ".Codex/settings.local.json",
    "Codex.local.md",
}
SOURCE_SUFFIXES = {".c", ".cc", ".cpp", ".h", ".ino", ".js", ".py", ".sh"}
FORBIDDEN = re.compile(
    r"(?i)(BEGIN [A-Z ]*PRIVATE KEY|api[_-]?key\s*[:=]|password\s*[:=]|"
    + "/" + "Users/|" + "Hon" + "da)"
)


def tracked_files():
    output = subprocess.check_output(
        ["git", "ls-files", "-z"], cwd=ROOT
    ).decode().split("\0")
    return [ROOT / item for item in output if item]


def main():
    ignores = set((ROOT / ".gitignore").read_text().splitlines())
    missing = REQUIRED_IGNORES - ignores
    if missing:
        raise SystemExit(f"missing required ignore entries: {sorted(missing)}")
    failures = []
    retired_panel_file = ROOT / "firmware/ES3C40PLvglGauge/lcdwiki_st7796_init.h"
    if retired_panel_file.exists():
        failures.append("unlicensed LCDWIKI panel sequence is present")
    adafruit_notice = ROOT / "LICENSES/Adafruit-ST7796S-MIT.txt"
    if not adafruit_notice.is_file():
        failures.append("Adafruit ST7796S MIT notice is missing")
    if not (ROOT / "LICENSE").is_file():
        failures.append("Apache-2.0 licence is missing")
    if not (ROOT / "NOTICE").is_file():
        failures.append("Apache NOTICE file is missing")
    for path in tracked_files():
        if not path.is_file():
            continue
        if path.suffix in SOURCE_SUFFIXES:
            lines = path.read_text(errors="strict").splitlines()
            if len(lines) > 400:
                failures.append(f"{path.relative_to(ROOT)}: {len(lines)} lines")
        if (
            path.is_file()
            and path.stat().st_size < 2_000_000
            and path.name != "THIRD_PARTY_NOTICES.md"
        ):
            match = FORBIDDEN.search(path.read_text(errors="ignore"))
            if match:
                failures.append(
                    f"{path.relative_to(ROOT)}: forbidden release text {match.group(0)!r}"
                )
    if failures:
        raise SystemExit("release hygiene failed:\n" + "\n".join(failures))
    print("PASS: required ignores, <=400-line sources, and sanitized text")


if __name__ == "__main__":
    main()
