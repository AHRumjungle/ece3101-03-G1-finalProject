#include "BOSS_Stepper.h"


BossStepper::BossStepper(int newStepPin, int newDirPin){
    stepPin = newStepPin;
    dirPin = newDirPin;

    pinMode(stepPin, OUTPUT);
    pinMode(dirPin, OUTPUT);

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

void BossStepper::home(){
    //TODO: Make Home

    pos = 0;
    isHome = true;
}