"""Quick Arduino data check without opening the Pygame radar window.

Example: python serial_monitor.py --port COM4 --baud 9600
Quit with Ctrl+C. The Arduino must send angle,distance followed by a newline.
"""

import argparse
import sys

from radar_data import parse_reading


def main() -> int:
    parser = argparse.ArgumentParser(description="Check Arduino angle/distance USB serial data")
    parser.add_argument("--port", required=True, help="Arduino serial port, e.g. COM4")
    parser.add_argument("--baud", type=int, default=9600, help="Must match Serial.begin(baud)")
    args = parser.parse_args()
    if args.baud <= 0:
        parser.error("--baud must be positive")

    try:
        import serial
    except ImportError:
        print("Missing PySerial: run python -m pip install -r requirements.txt", file=sys.stderr)
        return 1

    try:
        with serial.Serial(args.port, args.baud, timeout=1) as connection:
            print(f"Connected to {args.port} at {args.baud} baud. Press Ctrl+C to stop.")
            print("Waiting for data (Arduino may reset when the port opens)...")
            while True:
                raw = connection.readline()
                if not raw:
                    continue
                line = raw.decode("ascii", errors="replace").strip()
                reading = parse_reading(line)
                if reading is None:
                    print(f"Ignored invalid line: {line!r}")
                elif reading.distance_cm <= 0:
                    print(f"Angle {reading.angle:g} deg | No echo")
                else:
                    print(f"Angle {reading.angle:g} deg | Distance {reading.distance_cm:g} cm")
    except KeyboardInterrupt:
        print("\nStopped serial monitoring.")
        return 0
    except (serial.SerialException, OSError) as error:
        print(f"Cannot use {args.port}: {error}", file=sys.stderr)
        print("Check the USB cable, port number, baud rate and close Arduino Serial Monitor.", file=sys.stderr)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
