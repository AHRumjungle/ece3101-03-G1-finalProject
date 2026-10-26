#include "stepper.h"

#include <xc.h>


#ifndef _XTAL_FREQ
#define _XTAL_FREQ 16000000UL   // 16 MHz HFINTOSC
#endif


//Globals
static int16_t pos;
static uint8_t isHome;
//

void initStepper(void){
    //Set up output on defined stepper pins
    //Should only be called once

    STEPPER_DIR_PIN_TRIS = 0;
    STEPPER_STEP_PIN_TRIS = 0;
    STEPPER_LIMIT_PIN_TRIS = 0;

    pos = 0;
    isHome = 0;

}

////



void stepCW(void){
    STEPPER_DIR_PIN = 0;

    STEPPER_STEP_PIN = 1;

    __delay_ms(STEPPER_SINGLE_STEP_COUNTER);

    STEPPER_STEP_PIN = 0;
}

////

void stepCCW(void){
    STEPPER_DIR_PIN = 1;

    STEPPER_STEP_PIN = 1;

    __delay_ms(STEPPER_SINGLE_STEP_COUNTER);

    STEPPER_STEP_PIN = 0;
}

////

void stepTo(int newPos){

    if(newPos == pos) return;

    int8_t polarity = 0;

    if(newPos > pos){
        STEPPER_DIR_PIN = 0;
        polarity = 1;
    }else{
        STEPPER_DIR_PIN = 1;
        polarity = -1;
    }


    while(1){

        //Break Check
        if(polarity == 1){
            if(pos >= newPos) break; 
        }else if(polarity == -1){
            if(pos <= newPos) break;
        }else{
            break;
        }


        pos += polarity;

        STEPPER_STEP_PIN = 1;

        __delay_us((unsigned long)(STEPPER_NORMAL_COUNTER/2));

        STEPPER_STEP_PIN = 0;

        __delay_us((unsigned long)(STEPPER_NORMAL_COUNTER/2));
    }


}

///

int homeStepper(void){
    //TODO, add home logic w/ Limit switch

    pos = 0;
    isHome = 1;
    return 1;
}

////
int getPos(void){
    return pos;
} 