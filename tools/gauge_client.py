"""Local USB bench client using only Python's standard serial/TTY facilities.

CAPTURE reads the actual LVGL pixels sent to the panel; it is not a mockup.
Pillow (already used for this project's assets) converts the capture to PNG.
"""

import argparse
import fcntl
import os
import select
import struct
import termios
import time
import tty
from pathlib import Path


class Gauge:
    def __init__(self, port="/dev/cu.usbmodem1101"):
        self.fd = os.open(port, os.O_RDWR | os.O_NOCTTY | os.O_NONBLOCK)
        try:
            fcntl.flock(self.fd, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError:
            os.close(self.fd)
            raise RuntimeError("Another bench client is using the gauge port") from None
        tty.setraw(self.fd)
        attributes = termios.tcgetattr(self.fd)
        attributes[4] = attributes[5] = termios.B115200
        termios.tcsetattr(self.fd, termios.TCSANOW, attributes)
        self.pending = b""

    def close(self):
        os.close(self.fd)

    def read(self, timeout=1):
        if select.select([self.fd], [], [], timeout)[0]:
            try:
                return os.read(self.fd, 65536)
            except BlockingIOError:
                return b""
        return b""

    def line(self, timeout=5):
        end = time.monotonic() + timeout
        while b"\n" not in self.pending:
            if time.monotonic() >= end:
                raise TimeoutError("Gauge did not send a complete line")
            self.pending += self.read(0.1)
        line, self.pending = self.pending.split(b"\n", 1)
        return line.decode("utf-8", errors="replace").strip()

    def send(self, command, wait=0.4):
        os.write(self.fd, (command + "\n").encode())
        deadline = time.monotonic() + wait
        output = []
        while time.monotonic() < deadline:
            self.pending += self.read(0.03)
            while b"\n" in self.pending:
                line, self.pending = self.pending.split(b"\n", 1)
                output.append(line.decode("utf-8", errors="replace").strip())
        return output

    def capture_raw(self):
        os.write(self.fd, b"CAPTURE\n")
        while True:
            header = self.line(15)
            if header.startswith("FRAME "):
                _, width, height, length = header.split()
                width, height, length = int(width), int(height), int(length)
                break
            if header.startswith("ERROR"):
                raise RuntimeError(header)
        deadline = time.monotonic() + 45
        progress = time.monotonic()
        while len(self.pending) < length:
            if time.monotonic() > deadline or time.monotonic() - progress > 8:
                raise TimeoutError("Incomplete frame capture")
            chunk = self.read(0.1)
            if chunk:
                self.pending += chunk
                progress = time.monotonic()
        raw, self.pending = self.pending[:length], self.pending[length:]
        marker = self.line()
        if not marker:
            marker = self.line()
        if not marker.startswith("FRAME_END"):
            raise RuntimeError("Missing frame terminator: " + marker)
        parts = marker.split()
        if len(parts) == 2:
            checksum = 2166136261
            for byte in raw:
                checksum = ((checksum ^ byte) * 16777619) & 0xFFFFFFFF
            if checksum != int(parts[1], 16):
                raise RuntimeError("Frame checksum mismatch")
        return width, height, raw

    def capture(self, destination):
        from PIL import Image

        width, height, raw = self.capture_raw()
        colours = [
            (
                ((v >> 11) & 31) * 255 // 31,
                ((v >> 5) & 63) * 255 // 63,
                (v & 31) * 255 // 31,
            )
            for (v,) in struct.iter_unpack("<H", raw)
        ]
        image = Image.new("RGB", (width, height))
        image.putdata(colours)
        destination = Path(destination)
        destination.parent.mkdir(parents=True, exist_ok=True)
        image.save(destination)
        return image


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("commands", nargs="*")
    parser.add_argument("--capture")
    parser.add_argument("--port", default="/dev/cu.usbmodem1101")
    args = parser.parse_args()
    gauge = Gauge(args.port)
    try:
        for command in args.commands:
            for line in gauge.send(command):
                print(line)
        if args.capture:
            gauge.capture(args.capture)
            print(f"Captured panel pixels to {args.capture}")
    finally:
        gauge.close()
