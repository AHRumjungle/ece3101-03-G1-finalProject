
import pygame
import math

# ------------------------------------------------
# 1. INITIALIZE PYGAME
# ------------------------------------------------
pygame.init()

WIDTH = 1000
HEIGHT = 650

screen = pygame.display.set_mode((WIDTH, HEIGHT))
pygame.display.set_caption("Ultrasonic Radar Display")

clock = pygame.time.Clock()

# ------------------------------------------------
# 2. DEFINE COLORS
# ------------------------------------------------
BLACK = (0, 0, 0)
GREEN = (0, 255, 0)
DARK_GREEN = (0, 100, 0)
RED = (255, 0, 0)

# ------------------------------------------------
# 3. RADAR SETTINGS
# ------------------------------------------------
CENTER_X = WIDTH // 2
CENTER_Y = HEIGHT - 75

MAX_RADIUS = 400
MAX_DISTANCE = 100

font = pygame.font.SysFont("Arial", 18)

# Simulated objects (angle, distance in cm)
objects = [
    (30, 40),
    (75, 65),
    (140, 25)
]

# How long detected objects remain visible
DETECTION_HOLD_MS = 2000

# Store detected objects
detections = {}

# Store the most recently detected object
last_detection = None

# ------------------------------------------------
# 4. DRAW RADAR GRID
# ------------------------------------------------
def draw_grid():

    # Draw semicircular distance rings
    for radius in [100, 200, 300, 400]:

        points = []

        for angle in range(181):

            radians = math.radians(angle)

            x = CENTER_X + radius * math.cos(radians)
            y = CENTER_Y - radius * math.sin(radians)

            points.append((int(x), int(y)))

        pygame.draw.lines(
            screen, DARK_GREEN, False, points, 2
        )

        # Display distance labels
        distance = int(radius / MAX_RADIUS * MAX_DISTANCE)

        label = font.render(
            f"{distance} cm", True, GREEN
        )

        screen.blit(
            label,
            (CENTER_X + 10, CENTER_Y - radius - 25)
        )

    # Draw angle lines and labels
    for angle in range(0, 181, 30):

        radians = math.radians(angle)

        end_x = CENTER_X + MAX_RADIUS * math.cos(radians)
        end_y = CENTER_Y - MAX_RADIUS * math.sin(radians)

        pygame.draw.line(
            screen,
            DARK_GREEN,
            (CENTER_X, CENTER_Y),
            (int(end_x), int(end_y)),
            2
        )

        angle_label = font.render(
            f"{angle}°", True, GREEN
        )

        label_radius = MAX_RADIUS + 25

        label_x = CENTER_X + label_radius * math.cos(radians)
        label_y = CENTER_Y - label_radius * math.sin(radians)

        label_rect = angle_label.get_rect(
            center=(int(label_x), int(label_y))
        )

        screen.blit(angle_label, label_rect)

    # Draw horizontal baseline
    pygame.draw.line(
        screen,
        GREEN,
        (CENTER_X - MAX_RADIUS, CENTER_Y),
        (CENTER_X + MAX_RADIUS, CENTER_Y),
        2
    )

# ------------------------------------------------
# 5. DRAW SCANNING LINE
# ------------------------------------------------
def draw_scan_line(angle):

    radians = math.radians(angle)

    end_x = CENTER_X + MAX_RADIUS * math.cos(radians)
    end_y = CENTER_Y - MAX_RADIUS * math.sin(radians)

    pygame.draw.line(
        screen,
        GREEN,
        (CENTER_X, CENTER_Y),
        (int(end_x), int(end_y)),
        3
    )

# ------------------------------------------------
# 6. CHECK FOR SIMULATED OBJECT DETECTIONS
# ------------------------------------------------
def update_simulated_detections(angle):

    global last_detection

    # Get the current time in milliseconds
    current_time = pygame.time.get_ticks()

    # Check whether the scan reaches an object
    for object_angle, distance in objects:

        if abs(angle - object_angle) <= 0.5:

            # Store detected object and time
            detections[object_angle] = (
                distance,
                current_time
            )

            # Save the latest detection
            last_detection = (
                object_angle,
                distance,
                current_time
            )

    # Remove old detections after 2 seconds
    for object_angle in list(detections):

        distance, detected_time = detections[object_angle]

        if current_time - detected_time > DETECTION_HOLD_MS:
            del detections[object_angle]

# ------------------------------------------------
# 7. DRAW DETECTED OBJECTS
# ------------------------------------------------
def draw_objects():

    # Only draw objects that have been detected
    for angle, (distance, detected_time) in detections.items():

        # Convert distance into pixels
        radius = (distance / MAX_DISTANCE) * MAX_RADIUS

        # Convert angle into radians
        radians = math.radians(angle)

        # Calculate coordinates
        x = CENTER_X + radius * math.cos(radians)
        y = CENTER_Y - radius * math.sin(radians)

        # Draw a red detection dot
        pygame.draw.circle(
            screen,
            RED,
            (int(x), int(y)),
            7
        )

# ------------------------------------------------
# 8. DISPLAY ANGLE AND DISTANCE
# ------------------------------------------------
def draw_information(angle):

    # Display current scanning angle
    angle_text = font.render(
        f"Scanning Angle: {angle}°",
        True,
        GREEN
    )

    screen.blit(angle_text, (30, 610))

    # Check if a recent detection exists
    if last_detection is not None:

        object_angle, distance, detected_time = last_detection

        elapsed = pygame.time.get_ticks() - detected_time

        if elapsed <= DETECTION_HOLD_MS:
            message = (
                f"Last Detection: {distance} cm "
                f"at {object_angle}°"
            )
        else:
            message = "Last Detection: None"

    else:
        message = "Last Detection: None"

    distance_text = font.render(message, True, RED)

    screen.blit(distance_text, (325, 610))

# ------------------------------------------------
# 9. SCANNING SETTINGS
# ------------------------------------------------
scan_angle = 0
scan_direction = 1
SCAN_SPEED = 1

running = True

# ------------------------------------------------
# 10. MAIN PROGRAM LOOP
# ------------------------------------------------
while running:

    # Check whether the window is closed
    for event in pygame.event.get():

        if event.type == pygame.QUIT:
            running = False

    # Clear the previous frame
    screen.fill(BLACK)

    # Check for simulated detections
    update_simulated_detections(scan_angle)

    # Draw radar grid
    draw_grid()

    # Draw detected objects
    draw_objects()

    # Draw green scanning line
    draw_scan_line(scan_angle)

    # Display angle and distance
    draw_information(scan_angle)

    # Update scanning angle
    scan_angle += SCAN_SPEED * scan_direction

    # Reverse direction at 180 degrees
    if scan_angle >= 180:
        scan_angle = 180
        scan_direction = -1

    # Reverse direction at 0 degrees
    elif scan_angle <= 0:
        scan_angle = 0
        scan_direction = 1

    # Update screen
    pygame.display.flip()

    # Maintain approximately 60 FPS
    clock.tick(60)

pygame.quit()
