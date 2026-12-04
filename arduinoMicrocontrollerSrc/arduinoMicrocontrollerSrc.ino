#include "BOSS_Ultrasonic.h"
#include "BOSS_Stepper.h"

#define SWEEP_DEG 90 //Full angle centered on 90 deg / pos = 0


#define STP_STEP_PIN 21
#define STP_DIR_PIN 20
#define STP_HOME_PIN 7

#define FULL_STEP 360.0 / (1.80 / 4)

//Prototypes
void sendUSData(USReturn data);
uint16_t posToAngel(int16_t pos);

//Main stepper object
BossStepper stp(STP_STEP_PIN, STP_DIR_PIN, STP_HOME_PIN);


int16_t halfSweepSteps;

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

    halfSweepSteps = (uint16_t)(((float)SWEEP_DEG * 4.0) / (1.85 * 2.0));

    stp.stepTo(-halfSweepSteps);

}

void loop() {

    for(int i = -halfSweepSteps; i < halfSweepSteps; i += 1){
        stp.stepTo(i);

        USReturn US = sendUSPulse();


        sendUSData(US, posToAngel(stp.getPos())); 
    }

    for(int i = halfSweepSteps; i > -halfSweepSteps; i -= 1){
        stp.stepTo(i);

        USReturn US = sendUSPulse();

        sendUSData(US, posToAngel(stp.getPos()));
        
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

uint16_t posToAngel(int16_t pos){
    return 180 - (uint16_t)(stp.getPos() * 1.80 * 0.25 + 90);
}