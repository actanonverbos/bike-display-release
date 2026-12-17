#!/usr/bin/env python3
"""Native 480x320 layout contracts for the shared LVGL dashboard."""

from __future__ import annotations

import os
from pathlib import Path
import subprocess
import sys
import tempfile

LAYOUTS = [
    "Race Bar", "Road Focus", "Apex Dial", "Ramp Tacho", "Twin Sweep",
    "Stereo Strip", "Performance", "Dial", "History", "Overview",
    "Matrix Speed", "Amber Console", "Vector HUD",
]


def capture(binary: str, layout: int, extreme: bool, work: Path) -> list[dict[str, object]]:
    rpm_max, rpm, speed, throttle = ((20000, 20000, 240, 100) if extreme
                                      else (9000, 4860, 42, 64))
    output = work / f"{layout}-{'max' if extreme else 'normal'}.ppm"
    env = os.environ | {
        "SDL_VIDEODRIVER": "dummy",
        "NOVA_SIM_SETTINGS": str(work / f"settings-{layout}-{extreme}.txt"),
    }
    command = [binary, "--layout", str(layout), "--theme", "0", "--rpm-max",
               str(rpm_max), "--rpm", str(rpm), "--speed", str(speed),
               "--throttle", str(throttle), "--no-demo", "--no-background",
               "--geometry", "--screenshot", str(output)]
    result = subprocess.run(command, env=env, check=True, text=True,
                            stdout=subprocess.PIPE, stderr=subprocess.PIPE)
    labels = []
    for line in result.stdout.splitlines():
        if not line.startswith("LABEL\t"):
            continue
        _, depth, x, y, width, height, intrinsic_w, intrinsic_h, text = line.split("\t", 8)
        labels.append({"depth": int(depth), "x": int(x), "y": int(y),
                       "w": int(width), "h": int(height), "iw": int(intrinsic_w),
                       "ih": int(intrinsic_h), "text": text})
    return labels


def require(condition: bool, message: str) -> None:
    if not condition:
        raise AssertionError(message)


def label(labels: list[dict[str, object]], text: str, *, min_y: int = 0) -> dict[str, object]:
    found = [item for item in labels if item["text"] == text and item["y"] >= min_y]
    require(bool(found), f"missing label {text!r}")
    return found[0]


def center(item: dict[str, object]) -> float:
    return int(item["x"]) + int(item["w"]) / 2


def check(layout_index: int, labels: list[dict[str, object]]) -> None:
    for item in labels:
        x, y, width, height = (int(item[key]) for key in ("x", "y", "w", "h"))
        require(x >= 6, f"{LAYOUTS[layout_index]} {item['text']!r} left edge {x}")
        require(y >= 0 and x + width <= 480 and y + height <= 320,
                f"{LAYOUTS[layout_index]} {item['text']!r} outside panel")
        require(int(item["iw"]) <= width and int(item["ih"]) <= height,
                f"{LAYOUTS[layout_index]} {item['text']!r} clips intrinsic text")
    status = label(labels, "MANUAL")
    require((status["x"], status["y"], status["w"]) == (26, 9, 93),
            f"{LAYOUTS[layout_index]} status contract changed")
    title = label(labels, LAYOUTS[layout_index])
    require(title["y"] == 9 and center(title) == 240,
            f"{LAYOUTS[layout_index]} title is not panel-centred")

    if layout_index == 0:
        require(not any(item["text"] == "SIMULATED READINGS" for item in labels),
                "Race Bar repeats source context in a footer")
        rpm = label(labels, "RPM", min_y=150)
        value = label(labels, "20000" if any(i["text"] == "20000" for i in labels) else "4860")
        require(abs(center(rpm) - center(value)) <= 1, "Race Bar RPM unit detached")
        require(int(rpm["y"]) >= int(value["y"]) + int(value["h"]),
                "Race Bar RPM unit intersects value")
        cards = [label(labels, title, min_y=200)
                 for title in ("COOLANT", "VOLTAGE", "THROTTLE")]
        require(len({item["y"] for item in cards}) == 1,
                "Race Bar channel cards do not share a baseline")
        require(cards[0]["y"] == 232, "Race Bar channel row moved unexpectedly")
    if layout_index == 6:
        rpm = label(labels, "RPM", min_y=150)
        value_text = "20000" if any(i["text"] == "20000" for i in labels) else "4860"
        value = label(labels, value_text)
        require(abs(center(rpm) - center(value)) <= 1,
                "Performance RPM unit detached")
        require(int(rpm["y"]) >= int(value["y"]) + int(value["h"]),
                "Performance RPM unit intersects value")
    if layout_index >= 10:
        row = sorted((item for item in labels if item["y"] >= 280), key=lambda item: item["x"])
        for left, right in zip(row, row[1:]):
            require(int(left["x"]) + int(left["w"]) <= int(right["x"]),
                    f"{LAYOUTS[layout_index]} bottom labels overlap")
        require(max(int(item["x"]) + int(item["w"]) for item in row) <= 474,
                f"{LAYOUTS[layout_index]} bottom row lacks right safe area")


def main() -> int:
    binary = sys.argv[1]
    with tempfile.TemporaryDirectory(prefix="nova-layout-") as directory:
        work = Path(directory)
        for layout_index in range(len(LAYOUTS)):
            for extreme in (False, True):
                check(layout_index, capture(binary, layout_index, extreme, work))
    print("Layout geometry passed: 13 layouts, normal + extreme values")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
