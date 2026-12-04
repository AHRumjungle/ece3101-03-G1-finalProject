#include "BOSS_Stepper.h"


BossStepper::BossStepper(uint8_t newStepPin, uint8_t newDirPin, uint8_t newHomePin){
    stepPin = newStepPin;
    dirPin = newDirPin;
    homePin = newHomePin;

    pinMode(stepPin, OUTPUT);
    pinMode(dirPin, OUTPUT);
    pinMode(homePin, INPUT);

    isHome = false;
}

////

BossStepper::~BossStepper(){
    //Deconstructor

    digitalWrite(stepPin, LOW);
    digitalWrite(dirPin, LOW);
}

////

void BossStepper::stepCW(){
    digitalWrite(dirPin, LOW);
    digitalWrite(stepPin, HIGH);

    _delay_us(SINGLE_STEP_DELAY_US);

    digitalWrite(stepPin, LOW);
}

////

void BossStepper::stepCCW(){
    digitalWrite(dirPin, HIGH);
    digitalWrite(stepPin, HIGH);

    _delay_us(SINGLE_STEP_DELAY_US);

    digitalWrite(stepPin, LOW);
}

////

bool BossStepper::stepTo(int16_t newPos){
    if(!isHome) return false;

    if(newPos == pos) return true;

    bool polarity;

    if(newPos > pos){
        polarity = 0;
    }else if(newPos < pos){
        polarity = 1;
    }


    while(true){
        if(pos == newPos) break;

        if(polarity == 0){
            stepCW();
            pos++;
        }else if(polarity == 1){
            stepCCW();
            pos--;
        }

        _delay_us(MULTI_STEP_DELAY_US);
    }

    return true;
}

////

bool BossStepper::home(){

    //Corse Find
    int timeout = 0;
    while(digitalRead(homePin) == LOW){
        stepCCW();

        delay(10);

        timeout++;
        if(timeout > 1000) return false;
    }

    for(int i = 0; i < 20; i++){
        stepCW();
        delay(10);
    }

    //Fine Find
    timeout = 0;
    while(digitalRead(homePin) == LOW){
        stepCCW();

        delay(25);

        timeout++;
        if(timeout > 40) return false;
    }


    pos = -HOME_OFFSET;
    isHome = true;

    //Step back a couple to prevent homing issues if stuck on switch
    BossStepper::stepTo(-HOME_OFFSET + 10);
    
    return true;
}

////

int16_t BossStepper::getPos(){
    return pos;
} 