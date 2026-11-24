"""Parse one line of sensor data sent by an Arduino.

Protocol: angle_degrees,distance_cm followed by a newline.
Examples: '45,30\n', '90,65.5\n', '120,-1\n' (no echo).
"""

from dataclasses import dataclass
import math


@dataclass(frozen=True)
class RadarReading:
    angle: float
    distance_cm: float


def parse_reading(line: str) -> RadarReading | None:
    """Return a valid reading, or None for incomplete/invalid serial data.

    Angles are between 0 and 180 degrees. Distances must be >= 0,
    except -1, which is the agreed no-echo sentinel. Zero is also
    interpreted as no detection for compatibility with some sketches.
    """
    parts = line.strip().split(",")
    if len(parts) != 2:
        return None

    try:
        angle = float(parts[0].strip())
        distance_cm = float(parts[1].strip())
    except ValueError:
        return None

    if not (math.isfinite(angle) and math.isfinite(distance_cm)):
        return None
    if not (0 <= angle <= 180):
        return None
    if distance_cm < 0 and distance_cm != -1:
        return None

    return RadarReading(angle=angle, distance_cm=distance_cm)
