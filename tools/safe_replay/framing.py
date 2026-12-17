"""Byte-preserving framing. Delimiters are opt-in, never assumed to be ELM."""

from .config import Framing


class Framer:
    def __init__(self, settings: Framing):
        self.delimiter = (
            bytes.fromhex(settings.delimiter_hex) if settings.delimiter_hex is not None else None
        )
        self.limit = settings.max_frame_bytes
        self.pending = b""

    def feed(self, chunk: bytes):
        if self.delimiter is None:
            if len(chunk) > self.limit:
                raise ValueError("notification exceeds frame limit")
            return [chunk]  # Notification boundary, not a claimed protocol message.
        self.pending += chunk
        frames = []
        while self.delimiter in self.pending:
            frame, remainder = self.pending.split(self.delimiter, 1)
            if len(frame) > self.limit:
                raise ValueError("delimited frame exceeds limit")
            frames.append(frame)
            self.pending = remainder
        # Permit a delimiter prefix after a maximal payload.
        allowance = len(self.delimiter) - 1
        if len(self.pending) > self.limit + allowance:
            raise ValueError("unterminated frame exceeds limit")
        return frames

    def finish(self):
        partial, self.pending = self.pending, b""
        return partial
