"""LIVE Arduino radar PC display (no simulation or pre-programmed objects).

Requires pygame and pyserial. Arduino sends one newline-terminated line
per reading, e.g. 45,30.
"""

import argparse
import math
import sys
import time

import pygame

from radar_data import RadarReading, parse_reading

# -------------------------------------------------------------
# DISPLAY SETTINGS
# -------------------------------------------------------------
WIDTH, HEIGHT = 1000, 650
CENTER_X = WIDTH // 2
CENTER_Y = HEIGHT - 80
MAX_RADIUS = 400

BLACK = (3, 12, 8)
GREEN = (82, 244, 135)
DARK_GREEN = (23, 96, 49)
RED = (255, 78, 78)
MUTED = (142, 190, 158)

def point_on_radar(angle: float, radius: float) -> tuple[int, int]:
    """Convert angle and radius into Pygame screen coordinates."""
    radians = math.radians(angle)
    return (
        round(CENTER_X + radius * math.cos(radians)),
        round(CENTER_Y - radius * math.sin(radians)),
    )


def draw_grid(screen: pygame.Surface, font: pygame.font.Font, max_distance: float) -> None:
    """Draw distance rings, angle lines, and labels."""
    for fraction in (0.25, 0.5, 0.75, 1.0):
        radius = MAX_RADIUS * fraction
        points = [point_on_radar(angle, radius) for angle in range(181)]
        pygame.draw.lines(screen, DARK_GREEN, False, points, 2)
        label = font.render(f"{max_distance * fraction:g} cm", True, GREEN)
        screen.blit(label, (CENTER_X + 12, CENTER_Y - radius - 22))

    for angle in range(0, 181, 30):
        pygame.draw.line(
            screen, DARK_GREEN, (CENTER_X, CENTER_Y),
            point_on_radar(angle, MAX_RADIUS), 1,
        )
        text = font.render(f"{angle}\N{DEGREE SIGN}", True, GREEN)
        label_center = point_on_radar(angle, MAX_RADIUS + 30)
        screen.blit(text, text.get_rect(center=label_center))

    pygame.draw.line(
        screen, GREEN,
        (CENTER_X - MAX_RADIUS, CENTER_Y),
        (CENTER_X + MAX_RADIUS, CENTER_Y), 2,
    )


def draw_scan_line(screen: pygame.Surface, angle: float) -> None:
    pygame.draw.line(
        screen, GREEN,
        (CENTER_X, CENTER_Y),
        point_on_radar(angle, MAX_RADIUS), 3,
    )
    pygame.draw.circle(screen, GREEN, (CENTER_X, CENTER_Y), 5)


def draw_detections(
    screen: pygame.Surface,
    detections: dict[int, tuple[float, int]],
    max_distance: float,
) -> None:
    """Draw only the recent, valid measurements (not fixed objects)."""
    for angle, (distance_cm, _) in detections.items():
        radius = MAX_RADIUS * distance_cm / max_distance
        pygame.draw.circle(screen, RED, point_on_radar(angle, radius), 7)


def accept_reading(
    reading: RadarReading,
    detections: dict[int, tuple[float, int]],
    now_ms: int,
    max_distance: float,
) -> None:
    """Keep a valid hit at an angle; clear that angle if there is no hit."""
    angle_bin = round(reading.angle)
    if 0 < reading.distance_cm <= max_distance:
        detections[angle_bin] = (reading.distance_cm, now_ms)
    else:
        # -1, 0, or out of range: no detection at this angle.
        detections.pop(angle_bin, None)


def expire_detections(
    detections: dict[int, tuple[float, int]], now_ms: int, hold_ms: int
) -> None:
    for angle, (_, detected_at) in list(detections.items()):
        if now_ms - detected_at > hold_ms:
            del detections[angle]


class ArduinoSerial:
    """Collect serial lines without blocking the Pygame drawing loop."""

    def __init__(self, port: str, baud: int):
        import serial  # Imported only in Arduino mode.
        self.connection = serial.Serial(port, baudrate=baud, timeout=0)
        self.buffer = bytearray()

    def poll(self) -> list[RadarReading]:
        """Read all complete lines currently available from the Arduino."""
        # Cap work per frame so a noisy board cannot freeze the display.
        available = min(self.connection.in_waiting, 4096)
        if available:
            self.buffer.extend(self.connection.read(available))

        readings = []
        while b"\n" in self.buffer:
            raw, _, remainder = self.buffer.partition(b"\n")
            self.buffer = bytearray(remainder)
            reading = parse_reading(raw.decode("ascii", errors="replace"))
            if reading is not None:
                readings.append(reading)

        # Recover if the Arduino prints unending or malformed lines.
        if len(self.buffer) > 2048:
            self.buffer.clear()

        return readings

    def close(self) -> None:
        self.connection.close()


def list_ports() -> None:
    try:
        from serial.tools import list_ports as available_ports
    except ImportError:
        sys.exit("PySerial is missing. Install dependencies: python -m pip install -r requirements.txt")
    ports = list(available_ports.comports())
    if not ports:
        print("No serial ports found. Connect the Arduino with a USB data cable.")
    for port in ports:
        print(f"{port.device} - {port.description}")


def main() -> int:
    parser = argparse.ArgumentParser(description="Ultrasonic radar PC display")
    parser.add_argument("--port", help="Arduino serial port, e.g. COM4 (required to run the display)")
    parser.add_argument("--list-ports", action="store_true", help="List available serial ports and exit")
    parser.add_argument("--baud", type=int, default=9600, help="Serial baud rate (default: 9600)")
    parser.add_argument("--max-distance", type=float, default=100.0, help="Radar range in cm (default: 100)")
    parser.add_argument("--hold-ms", type=int, default=1000, help="Red dot lifetime in milliseconds")
    parser.add_argument("--duration", type=float, default=0, help=argparse.SUPPRESS)
    args = parser.parse_args()

    if args.list_ports:
        list_ports()
        return 0
    if not args.port:
        parser.error("Live radar requires --port COMx. Use --list-ports to find your Arduino.")
    if args.baud <= 0 or args.max_distance <= 0 or args.hold_ms < 0 or args.duration < 0:
        parser.error("Baud and maximum distance must be positive; hold and duration must not be negative")

    try:
        receiver = ArduinoSerial(args.port, args.baud)
    except (ImportError, OSError) as error:
        print(f"Could not open Arduino on {args.port}: {error}", file=sys.stderr)
        print("Check the COM port and close the Arduino Serial Monitor.", file=sys.stderr)
        return 1

    pygame.init()
    try:
        screen = pygame.display.set_mode((WIDTH, HEIGHT))
        pygame.display.set_caption("Ultrasonic Radar Display")
        clock = pygame.time.Clock()
        title_font = pygame.font.SysFont("consolas", 27, bold=True)
        label_font = pygame.font.SysFont("arial", 18)
        info_font = pygame.font.SysFont("consolas", 21)

        detections: dict[int, tuple[float, int]] = {}
        current = RadarReading(angle=0, distance_cm=-1)
        # Remember the most recent valid hit even after the scan moves away.
        last_detection: RadarReading | None = None
        last_data_ms = None
        started = time.monotonic()
        running = True

        while running:
            clock.tick(60)  # Refresh at up to 60 frames per second.
            for event in pygame.event.get():
                if event.type == pygame.QUIT or (
                    event.type == pygame.KEYDOWN and event.key == pygame.K_ESCAPE
                ):
                    running = False
                elif event.type == pygame.KEYDOWN and event.key == pygame.K_c:
                    # Optional: clear the last detected object with the C key.
                    last_detection = None

            if args.duration and time.monotonic() - started >= args.duration:
                running = False
            if not running:
                break

            now_ms = pygame.time.get_ticks()

            # The Arduino is the ONLY source of angle and distance readings.
            try:
                readings = receiver.poll()
            except OSError as error:
                # A disconnected USB device can interrupt an active session.
                print(f"Arduino connection lost: {error}", file=sys.stderr)
                return 1

            for reading in readings:
                current = reading
                last_data_ms = now_ms
                accept_reading(reading, detections, now_ms, args.max_distance)

                # No echo (0 or -1) and out-of-range readings do not
                # overwrite the last real detection.
                if 0 < reading.distance_cm <= args.max_distance:
                    last_detection = reading

            expire_detections(detections, now_ms, args.hold_ms)

            screen.fill(BLACK)
            title = title_font.render("ULTRASONIC RADAR DISPLAY", True, GREEN)
            screen.blit(title, (25, 20))

            if last_data_ms is None:
                status = f"CONNECTED {args.port} - waiting for first Arduino reading..."
            elif now_ms - last_data_ms > 3000:
                status = f"NO DATA - check Arduino output on {args.port}"
            else:
                status = f"LIVE ARDUINO - {args.port} @ {args.baud} baud"
            screen.blit(label_font.render(status, True, MUTED), (28, 60))

            draw_grid(screen, label_font, args.max_distance)
            draw_detections(screen, detections, args.max_distance)
            # Never simulate a sweep while awaiting actual Arduino data.
            if last_data_ms is not None:
                draw_scan_line(screen, current.angle)

            if last_data_ms is None or now_ms - last_data_ms > 3000:
                distance_label = "Waiting for Arduino"
            elif current.distance_cm == -1 or current.distance_cm == 0:
                distance_label = "No echo"
            elif current.distance_cm > args.max_distance:
                distance_label = "Out of range"
            else:
                distance_label = f"{current.distance_cm:.1f} cm"

            # Two-line information panel below the radar baseline.
            screen.blit(
                info_font.render(
                    f"ANGLE: {current.angle:5.1f} deg" if last_data_ms is not None else "ANGLE: --",
                    True, GREEN
                ),
                (25, 584),
            )
            screen.blit(
                info_font.render(f"DISTANCE: {distance_label}", True, RED),
                (335, 584),
            )

            if last_detection is None:
                last_label = "LAST DETECTED: None yet  (press C to clear)"
            else:
                last_label = (
                    f"LAST DETECTED: {last_detection.distance_cm:.1f} cm"
                    f" at {last_detection.angle:.1f} deg  (C to clear)"
                )
            screen.blit(info_font.render(last_label, True, RED), (25, 615))
            pygame.display.flip()

        return 0
    finally:
        receiver.close()
        pygame.quit()


if __name__ == "__main__":
    raise SystemExit(main())
