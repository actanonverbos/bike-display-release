"""Validate explicit transport settings without inventing adapter identifiers."""

import json
import math
from dataclasses import asdict, dataclass
from pathlib import Path
from typing import Optional
from uuid import UUID


def positive_seconds(value):
    number = float(value)
    if not math.isfinite(number) or not 0 < number <= 3600:
        raise ValueError("seconds must be finite, greater than zero and at most 3600")
    return number


@dataclass(frozen=True)
class Framing:
    delimiter_hex: Optional[str] = None
    max_frame_bytes: int = 65536

    def __post_init__(self):
        if type(self.max_frame_bytes) is not int or not 1 <= self.max_frame_bytes <= 65536:
            raise ValueError("max_frame_bytes must be an integer from 1 to 65536")
        if self.delimiter_hex is not None:
            delimiter = bytes.fromhex(self.delimiter_hex)
            if not 1 <= len(delimiter) <= 16:
                raise ValueError("delimiter_hex must contain 1 to 16 bytes, or be null")


@dataclass(frozen=True)
class CaptureConfig:
    device: str
    service_uuid: str
    notify_uuid: str
    framing: Framing

    @classmethod
    def load(cls, path):
        return cls.from_dict(json.loads(Path(path).read_text()))

    @classmethod
    def from_dict(cls, data):
        expected = {"device", "service_uuid", "notify_uuid", "framing"}
        if not isinstance(data, dict) or set(data) != expected:
            raise ValueError(f"config must contain exactly {sorted(expected)}")
        device = data["device"]
        if not isinstance(device, str) or not device.strip() or "REPLACE" in device:
            raise ValueError("device must be an explicit identifier returned by scan")
        return cls(
            device,
            str(UUID(data["service_uuid"])),
            str(UUID(data["notify_uuid"])),
            Framing(**data["framing"]),
        )

    def metadata(self):
        return asdict(self)
