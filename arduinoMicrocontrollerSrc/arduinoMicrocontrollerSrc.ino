#include "BOSS_Ultrasonic.h"
#include "BOSS_Stepper.h"

#define STP_STEP_PIN 21
#define STP_DIR_PIN 20
#define STP_HOME_PIN 7

void sendUSData(USReturn data);

BossStepper stp(STP_STEP_PIN, STP_DIR_PIN, STP_HOME_PIN);

void setup() {
    Serial.begin(9600);

    pinMode(LED_BUILTIN, OUTPUT);
    setupUS();

    digitalWrite(LED_BUILTIN, HIGH);
    delay(1000);
    digitalWrite(LED_BUILTIN, LOW);
    delay(100);

    if(!stp.home()){
        while(true){
            delay(100);
            //Latch if home is improper
        }
    }

    stp.stepTo(-200);
}

void loop() {

    for(int i = -200; i < 200; i += 2){
        stp.stepTo(i);

        USReturn US = sendUSPulse();


        uint16_t angle = 180 - (uint16_t)(stp.getPos() * 1.80 * 0.25 + 90);

        sendUSData(US, angle); 
    }

    for(int i = 200; i > -200; i -= 2){
        stp.stepTo(i);

        USReturn US = sendUSPulse();


        uint16_t angle = 180 - (uint16_t)(stp.getPos() * 1.80 * 0.25 + 90);

        sendUSData(US, angle);
        
    } 
}

////

void sendUSData(USReturn data, uint16_t angle){
    uint16_t distance = data.distance;

    Serial.print(angle);
    Serial.print(",");
    Serial.print(distance);
    Serial.print("\n");

}