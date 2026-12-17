"""Offline command preview for existing gauge USB grammar; never opens a port."""

import json
import math
from pathlib import Path


def preview(path):
    data = json.loads(Path(path).read_text())
    if data.get("origin") != "synthetic":
        raise ValueError("legacy USB preview accepts explicitly synthetic samples only")
    if data.get("schema") != "obd-stage1/normalized-preview-v1":
        raise ValueError("unknown normalized preview schema")
    commands, omitted = [], []
    fields = {"rpm": ("RPM", "rpm", 30000), "speed": ("SPEED", "km/h", 255)}
    for name, sample in data.get("signals", {}).items():
        if name not in fields:
            omitted.append({"signal": name, "reason": "unsupported_by_existing_USB_protocol"})
            continue
        command, unit, maximum = fields[name]
        if sample.get("status") != "valid":
            omitted.append({"signal": name, "reason": "unavailable_or_stale"})
            continue
        age, ttl = sample.get("age_ms"), sample.get("ttl_ms")
        if (
            type(age) not in (float, int)
            or type(ttl) not in (float, int)
            or not math.isfinite(age)
            or not math.isfinite(ttl)
            or age < 0
            or ttl <= 0
            or age >= ttl
        ):
            omitted.append({"signal": name, "reason": "invalid_or_expired_freshness"})
            continue
        value = sample.get("value")
        if sample.get("unit") != unit or type(value) is not int or not 0 <= value <= maximum:
            raise ValueError(f"invalid {name} unit/value; no clamping or assumed conversion")
        commands.append(f"{command} {value}")
    return {
        "mode": "dry_run_only",
        "origin": "synthetic",
        "serial_opened": False,
        "commands": (["DEMO OFF", "PAGE DASH"] + commands) if commands else [],
        "omitted": omitted,
        "live_bridge_ready": False,
        "limitation": "Gauge lacks validity/source/expiry commands; do not use for live data",
    }
