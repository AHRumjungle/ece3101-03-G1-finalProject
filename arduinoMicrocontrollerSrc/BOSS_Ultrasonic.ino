#include "BOSS_Ultrasonic.h"



void setupUS() {
  pinMode(US_TRIGPIN, OUTPUT);
  pinMode(US_ECHOPIN, INPUT);
  pinMode(US_LEDPIN, OUTPUT);
  pinMode(US_BUZZERPIN, OUTPUT);
}

USReturn sendUSPulse() {

  USReturn returnData;

  // Send ultrasonic pulse
  digitalWrite(US_TRIGPIN, LOW);
  delayMicroseconds(2);
  digitalWrite(US_TRIGPIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(US_TRIGPIN, LOW);

  // Measure echo
  long duration = pulseIn(US_ECHOPIN, HIGH, US_TIMEOUT_US);

  returnData.distance = duration * 0.0343 / 2;

  // Detect object within 20 cm
  if (duration > 0 && returnData.distance <= US_DECT_DISTANCE) {
    digitalWrite(US_LEDPIN, HIGH);
    tone(US_BUZZERPIN, 1000);
    returnData.detected = true;
  }
  else {
    digitalWrite(US_LEDPIN, LOW);
    noTone(US_BUZZERPIN);
    returnData.detected = false;
  }

  return returnData;

}
