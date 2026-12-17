"""Offline byte replay only. Never decode invented vehicle signals or access BLE."""

import math
import time

from .config import Framing
from .framing import Framer
from .journal import records


def replay(path, emit, *, speed=0, stale_after=2, sleep=time.sleep):
    if not math.isfinite(speed) or speed < 0:
        raise ValueError("speed must be finite and nonnegative (0 means no waiting)")
    if not math.isfinite(stale_after) or stale_after <= 0:
        raise ValueError("stale_after must be positive and finite")
    previous, last_rx, ended, stale = 0, None, False, False
    framer, origin = None, None

    def output(**fields):
        emit({"mode": "offline_replay", "origin": origin, "values": None, **fields})

    for record in records(path):
        now, kind = record["elapsed_ns"], record["event"]
        if kind == "session":
            origin = record["origin"]
            framer = Framer(Framing(**record["metadata"]["framing"]))
            output(event="session", status="unavailable", synthetic=origin == "synthetic")
        boundary = (last_rx or 0) + int(stale_after * 1e9)
        if not stale and now >= boundary:
            if speed:
                sleep(max(0, boundary - previous) / 1e9 / speed)
            output(
                event="freshness",
                status="stale" if last_rx is not None else "unavailable",
                elapsed_ns=boundary,
            )
            stale, previous = True, max(previous, boundary)
        if speed:
            sleep(max(0, now - previous) / 1e9 / speed)
        previous = now
        if kind == "rx":
            last_rx, stale = now, False
            for frame in framer.feed(bytes.fromhex(record["payload_hex"])):
                output(
                    event="frame",
                    elapsed_ns=now,
                    payload_hex=frame.hex(),
                    status="unvalidated_bytes",
                    boundary="delimiter" if framer.delimiter else "notification",
                )
        elif kind != "session":
            output(
                event=kind,
                elapsed_ns=now,
                detail=record.get("detail"),
                status="unavailable" if kind in {"error", "end"} else record.get("status"),
            )
        ended = kind == "end"
    partial = framer.finish()
    if partial:
        output(event="partial", payload_hex=partial.hex(), status="incomplete")
    output(event="replay_end", status="unavailable", complete=ended)
    return ended
