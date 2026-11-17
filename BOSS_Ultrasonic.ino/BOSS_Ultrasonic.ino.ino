// PIN CONNECTIONS
const int trigPin = 9;    // Ultrasonic Sensor TRIG
const int echoPin = 10;   // Ultrasonic Sensor ECHO
const int ledPin = 7;     // LED
const int buzzerPin = 6;  // Buzzer

// DETECTION SETTINGS
const int detectionDistance = 20; // Detection range in cm
const int angle = 90;              // Fixed sensor angle

void setup() {

  // Set up component pins
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  // Start serial communication with Processing
  Serial.begin(9600);
}

void loop() {

  // SEND ULTRASONIC PULSE
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // MEASURE DISTANCE
  long duration = pulseIn(echoPin, HIGH, 30000);

  int distance = 0;

  if (duration > 0) {
    distance = round(duration * 0.0343 / 2);
  }

  // OBJECT DETECTION
  // Turn on LED and buzzer if object is within 20 cm
  if (distance > 0 && distance <= detectionDistance) {

    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000);

  }
  else {

    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);

  }

  // SEND DATA TO PROCESSING
  // Format: angle,distance
  // Example: 90,25

  Serial.print(angle);
  Serial.print(",");
  Serial.println(distance);

  // Small delay before next measurement
  delay(100);
}

