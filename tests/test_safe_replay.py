import contextlib
import io
import json
import unittest
from pathlib import Path

from tools.safe_replay.__main__ import main


ROOT = Path(__file__).resolve().parents[1]
FIXTURES = ROOT / "tools" / "safe_replay" / "fixtures"


class SafeReplayTest(unittest.TestCase):
    def run_cli(self, *arguments):
        output = io.StringIO()
        with contextlib.redirect_stdout(output):
            status = main(list(arguments))
        return status, [json.loads(line) for line in output.getvalue().splitlines()]

    def test_replay_is_explicitly_offline_and_synthetic(self):
        status, records = self.run_cli(
            "replay", str(FIXTURES / "synthetic-notifications.jsonl")
        )
        self.assertEqual(status, 0)
        self.assertTrue(records)
        self.assertTrue(all(item["mode"] == "offline_replay" for item in records))
        self.assertTrue(all(item["origin"] == "synthetic" for item in records))
        self.assertTrue(all(item["values"] is None for item in records))

    def test_preview_never_opens_serial(self):
        status, records = self.run_cli(
            "bridge-preview", str(FIXTURES / "synthetic-normalized.json")
        )
        self.assertEqual(status, 0)
        self.assertEqual(len(records), 1)
        self.assertEqual(records[0]["origin"], "synthetic")
        self.assertFalse(records[0]["serial_opened"])
        self.assertFalse(records[0]["live_bridge_ready"])


if __name__ == "__main__":
    unittest.main()
