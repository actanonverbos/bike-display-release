#!/usr/bin/env python3
"""Shared Dashboard/Settings/Startup visual-system contracts."""

from __future__ import annotations

import os
from pathlib import Path
import subprocess
import sys
import tempfile


def geometry(binary: str, args: list[str], work: Path) -> tuple[list[dict], list[tuple]]:
    env = os.environ | {"SDL_VIDEODRIVER": "dummy",
                        "NOVA_SIM_SETTINGS": str(work / (args[0][2:] + ".txt"))}
    command = [binary, *args, "--geometry", "--screenshot", str(work / (args[0][2:] + ".ppm"))]
    result = subprocess.run(command, env=env, check=True, text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    labels, canvases = [], []
    for line in result.stdout.splitlines():
        fields = line.split("\t")
        if fields[0] == "LABEL":
            labels.append({"x": int(fields[2]), "y": int(fields[3]),
                           "w": int(fields[4]), "h": int(fields[5]),
                           "iw": int(fields[6]), "ih": int(fields[7]),
                           "text": fields[8]})
        elif fields[0] == "CANVAS":
            canvases.append(tuple(map(int, fields[2:6])))
    return labels, canvases


def one(labels: list[dict], text: str) -> dict:
    matches = [item for item in labels if item["text"] == text]
    if len(matches) != 1:
        raise AssertionError(f"expected one {text!r}, found {len(matches)}")
    return matches[0]


def contained(labels: list[dict]) -> None:
    for item in labels:
        assert item["x"] >= 0 and item["y"] >= 0
        assert item["x"] + item["w"] <= 480 and item["y"] + item["h"] <= 320
        assert item["iw"] <= item["w"] and item["ih"] <= item["h"], item["text"]


def main() -> int:
    with tempfile.TemporaryDirectory(prefix="nova-interface-") as directory:
        work = Path(directory)
        settings, _ = geometry(sys.argv[1], ["--settings"], work)
        startup, canvases = geometry(sys.argv[1], ["--hold-startup"], work)
        contained(settings);contained(startup)
        assert (one(settings, "NOVA")["x"], one(settings, "NOVA")["y"],
                one(settings, "NOVA")["w"]) == (0, 3, 480)
        assert (one(settings, "SETTINGS")["x"], one(settings, "SETTINGS")["y"],
                one(settings, "SETTINGS")["w"]) == (0, 19, 480)
        assert len({one(settings, tab)["y"] for tab in
                    ("DISPLAY", "BACKGROUND", "STARTUP", "DEMO")}) == 1
        assert (121, 105, 237, 54) in canvases
        assert (one(startup, "RIDER DISPLAY")["x"],
                one(startup, "RIDER DISPLAY")["y"]) == (90, 190)
        assert one(startup, "HOLD  /  TAP FOR SETTINGS")["y"] == 262
    print("Interface geometry passed: Settings hierarchy + Nova startup composition")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
