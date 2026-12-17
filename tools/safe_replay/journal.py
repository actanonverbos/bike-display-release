"""Versioned JSONL evidence with UTC and monotonic timing; exclusive creation."""

import json
import os
import time
from datetime import datetime, timezone

SCHEMA = "obd-stage1/v1"
EVENTS = {"session", "status", "rx", "tx_adapter_id", "error", "end"}


def utc_now():
    return datetime.now(timezone.utc).isoformat(timespec="microseconds")


class Journal:
    def __init__(self, path, *, origin, metadata, clock=time.monotonic_ns):
        if origin not in {"live", "synthetic"}:
            raise ValueError("origin must be live or synthetic")
        self.clock, self.start, self.origin = clock, clock(), origin
        self.seq = 0
        fd = os.open(path, os.O_WRONLY | os.O_CREAT | os.O_EXCL, 0o600)
        self.file = os.fdopen(fd, "w", encoding="utf-8")
        self.write("session", schema=SCHEMA, metadata=metadata)

    def write(self, kind, *, received_ns=None, **fields):
        if kind not in EVENTS:
            raise ValueError("unknown journal event")
        record = {
            "seq": self.seq,
            "event": kind,
            "origin": self.origin,
            "utc": utc_now(),
            "elapsed_ns": (self.clock() if received_ns is None else received_ns) - self.start,
            **fields,
        }
        self.file.write(json.dumps(record, allow_nan=False) + "\n")
        self.file.flush()
        self.seq += 1
        return record

    def close(self):
        self.file.close()


def records(path):
    """Stream a validated journal. A missing end is allowed but reported by replay."""
    previous, origin, ended = -1, None, False
    with open(path, encoding="utf-8") as source:
        for seq, line in enumerate(source):
            if len(line) > 150000:
                raise ValueError(f"record {seq} is too large")
            record = json.loads(line)
            if not isinstance(record, dict):
                raise ValueError(f"record {seq} must be an object")
            elapsed = record.get("elapsed_ns")
            if type(elapsed) is not int or elapsed < 0 or elapsed < previous:
                raise ValueError(f"record {seq} has invalid/non-monotonic timing")
            if (
                type(record.get("seq")) is not int
                or record["seq"] != seq
                or record.get("event") not in EVENTS
                or ended
            ):
                raise ValueError(f"record {seq} has invalid sequence/event")
            timestamp = datetime.fromisoformat(record["utc"])
            if timestamp.tzinfo is None:
                raise ValueError("UTC timestamps require a timezone")
            if seq == 0:
                origin = record.get("origin")
                if record.get("schema") != SCHEMA or record["event"] != "session":
                    raise ValueError("missing supported session header")
                if origin not in {"live", "synthetic"}:
                    raise ValueError("missing explicit live/synthetic origin")
            elif record["event"] == "session":
                raise ValueError("duplicate session header")
            if record.get("origin") != origin:
                raise ValueError("origin changed within journal")
            if record["event"] == "rx":
                payload = bytes.fromhex(record["payload_hex"])
                if not payload or len(payload) > 65536:
                    raise ValueError("invalid notification size")
            previous = elapsed
            ended = record["event"] == "end"
            yield record
    if origin is None:
        raise ValueError("empty journal")
