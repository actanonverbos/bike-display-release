"""Offline-only synthetic/review replay CLI; never opens Bluetooth or serial."""

import argparse
import json

from .bridge import preview
from .replay import replay


def emit(value):
    print(json.dumps(value, allow_nan=False), flush=True)


def main(argv=None):
    parser = argparse.ArgumentParser(
        description="Offline replay and synthetic gauge command preview (no device access)"
    )
    commands = parser.add_subparsers(dest="command", required=True)
    replay_command = commands.add_parser("replay")
    replay_command.add_argument("path")
    replay_command.add_argument("--speed", type=float, default=0)
    replay_command.add_argument("--stale-after", type=float, default=2)
    preview_command = commands.add_parser("bridge-preview")
    preview_command.add_argument("path")
    args = parser.parse_args(argv)
    if args.command == "replay":
        return 0 if replay(
            args.path, emit, speed=args.speed, stale_after=args.stale_after
        ) else 3
    emit(preview(args.path))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
