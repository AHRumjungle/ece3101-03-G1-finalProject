#include "BOSS_Ultrasonic.h"
#include "BOSS_Stepper.h"

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);

    setupUS();
}

void loop() {

    USReturn US = sendUSPulse();

    BossStepper stp(21, 20);

    stp.home();

    if(!stp.stepTo(-100)) digitalWrite(LED_BUILTIN, HIGH);
    stp.stepTo(0);

    
    
}
