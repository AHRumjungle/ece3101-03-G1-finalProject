const int trigPin = 9;
const int echoPin = 10;

// set up for sensor
void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

// distance in cm
float getDistance() {
  // send pulse
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  // measure echo
  long duration = pulseIn(echoPin, HIGH, 30000);

  // -1 if no echo is detected
  if (duration == 0) {
    return -1;
  }

  // convert time to distance (cm)
  return duration * 0.0343 / 2;
}

void loop() {
  float distance = getDistance();

  // Motor and display code will be added here
}
