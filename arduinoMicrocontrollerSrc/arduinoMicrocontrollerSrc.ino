#include "BOSS_Ultrasonic.h"

void setup() {
    pinMode(LED_BUILTIN, OUTPUT);

    setupUS();
}

void loop() {

    USReturn US = sendUSPulse();


    if(US.detected){
        digitalWrite(LED_BUILTIN, HIGH);
    }else{
        digitalWrite(LED_BUILTIN, LOW);
    }
    
    delay(500);
    
}
