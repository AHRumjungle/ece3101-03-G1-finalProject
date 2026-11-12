
import processing.serial.*;

Serial port;

int angle = 90;
int distance = 0;
int[] readings = new int[181];

void setup() {
  size(800, 500);

  // Check the console for available ports
  printArray(Serial.list());

  // Change 0 to your Arduino's port index
  port = new Serial(this, Serial.list()[0], 9600);
  port.bufferUntil('\n');
}

void draw() {
  background(0);

  float cx = width / 2;
  float cy = height - 65;
  float radius = 340;

  // Radar grid
  stroke(0, 120, 0);
  noFill();

  for (int r = 85; r <= 340; r += 85) {
    arc(cx, cy, 2*r, 2*r, PI, TWO_PI);
  }

  line(cx-radius, cy, cx+radius, cy);

  for (int a = 0; a <= 180; a += 30) {
    float x = cx + radius*cos(radians(a));
    float y = cy - radius*sin(radians(a));
    line(cx, cy, x, y);
  }

  // Detected objects
  stroke(255, 0, 0);
  strokeWeight(8);

  for (int a = 0; a <= 180; a++) {
    if (readings[a] > 0 && readings[a] <= 60) {
      float r = readings[a] * radius / 60;
      float x = cx + r*cos(radians(a));
      float y = cy - r*sin(radians(a));
      point(x, y);
    }
  }

  // Sweeping line
  stroke(0, 255, 0);
  strokeWeight(3);

  float x = cx + radius*cos(radians(angle));
  float y = cy - radius*sin(radians(angle));
  line(cx, cy, x, y);

  // Information
  fill(0, 255, 0);
  textSize(22);
  text("B.O.S.S. RADAR SYSTEM", 20, 35);

  textSize(18);
  text("Angle: " + angle + " degrees", 20, 65);
  text("Distance: " + distance + " cm", 20, 90);
}

void serialEvent(Serial p) {
  String data = p.readStringUntil('\n');

  if (data != null) {
    String[] values = split(trim(data), ',');

    if (values.length == 2) {
      try {
        int newAngle = Integer.parseInt(values[0]);
        int newDistance = Integer.parseInt(values[1]);

        if (newAngle >= 0 && newAngle <= 180) {
          angle = newAngle;
          distance = newDistance;
          readings[angle] = distance;
        }
      } catch (NumberFormatException e) {
        // Ignore malformed data
      }
    }
  }
}
