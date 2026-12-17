"""Exercise fragmented USB frames and corrupt/truncated transfer detection."""

import sys
import unittest
from pathlib import Path
from unittest.mock import patch

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools"))
from gauge_client import Gauge


def fingerprint(data):
    result = 2166136261
    for byte in data:
        result = ((result ^ byte) * 16777619) & 0xFFFFFFFF
    return result


class CaptureProtocol(unittest.TestCase):
    def client(self, chunks):
        gauge = Gauge.__new__(Gauge)
        gauge.fd = 1
        gauge.pending = b""
        pieces = iter(chunks)
        gauge.read = lambda timeout=1: next(pieces, b"")
        return gauge

    @patch("gauge_client.os.write")
    def test_fragmented_frame_and_following_state(self, write):
        raw = bytes([0, 248, 31, 0])
        packet = b"STATE page=STARTUP\nFRAME 2 1 4\n" + raw
        packet += f"\nFRAME_END {fingerprint(raw):08x}\nSTATE page=STARTUP\n".encode()
        gauge = self.client([packet[i : i + 3] for i in range(0, len(packet), 3)])
        self.assertEqual(gauge.capture_raw(), (2, 1, raw))
        self.assertEqual(gauge.line(), "STATE page=STARTUP")
        write.assert_called_once_with(1, b"CAPTURE\n")

    @patch("gauge_client.os.write")
    def test_bad_checksum_is_rejected(self, _write):
        gauge = self.client([b"FRAME 2 1 4\n\x00\xf8\x1f\x00\nFRAME_END 00000000\n"])
        with self.assertRaisesRegex(RuntimeError, "checksum"):
            gauge.capture_raw()

    @patch("gauge_client.os.write")
    def test_missing_terminator_is_rejected(self, _write):
        gauge = self.client([b"FRAME 2 1 4\n\x00\xf8\x1f\x00\nFRAME_ABORT\n"])
        with self.assertRaisesRegex(RuntimeError, "terminator"):
            gauge.capture_raw()

    @patch("gauge_client.os.write")
    def test_legacy_frame_is_still_supported(self, _write):
        gauge = self.client([b"FRAME 2 1 4\n\x00\xf8\x1f\x00\nFRAME_END\n"])
        self.assertEqual(gauge.capture_raw()[2], bytes([0, 248, 31, 0]))

    @patch("gauge_client.os.write")
    def test_stalled_frame_times_out(self, _write):
        gauge = self.client([b"FRAME 480 320 307200\n\x00\xf8"])
        with (
            patch("gauge_client.time.monotonic", side_effect=range(1000)),
            self.assertRaisesRegex(TimeoutError, "Incomplete frame"),
        ):
            gauge.capture_raw()


if __name__ == "__main__":
    unittest.main()
