const int trigPin = 9;
const int echoPin = 10;
const int ledPin = 7;
const int buzzerPin = 6;

const int detectionDistance = 20; // cm

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);

  Serial.begin(9600);
}

void loop() {
  // Send ultrasonic pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // Measure echo
  long duration = pulseIn(echoPin, HIGH, 30000);

  float distance = duration * 0.0343 / 2;

  // Detect object within 20 cm
  if (duration > 0 && distance <= detectionDistance) {
    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 1000);
    Serial.println("Object Detected!");
  }
  else {
    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
    Serial.println("No Object");
  }

  delay(100);
}
