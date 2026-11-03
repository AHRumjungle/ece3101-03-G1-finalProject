#include <xc.h>

#ifndef STEPPER_H
#define STEPPER_H


#define STEPPER_STEP_PIN_TRIS TRISDbits.RD0
#define STEPPER_STEP_PIN LATDbits.LATD0

#define STEPPER_DIR_PIN_TRIS TRISDbits.RD1
#define STEPPER_DIR_PIN LATDbits.LATD1

#define STEPPER_LIMIT_PIN_TRIS TRISDbits.RD2
#define STEPPER_LIMIT_PIN PORTDbits.RD2

#define STEPPER_STEPS_PER_ROTATION 200 //At 1.80 deg per step. Microsteeping divides this by 2,4,8,..


//Change to tune home point
//
#define STEPPER_HOME_POS 118
//
//
#define STEPPER_MS_MULT 1

//Following in US
#define STEPPER_NORMAL_COUNTER 7500 
#define STEPPER_HOME_COUNTER_CORSE 10000 
#define STEPPER_HOME_COUNTER_FINE 100000 
#define STEPPER_SINGLE_STEP_COUNTER 10 

void initStepper(void);

//1 Home successful
//0 No Home

//Blocking
void stepCCW(void);
void stepCW(void);

//Blocking
void stepTo(int newPos);

int homeStepper(void);

int getPos(void);

#endif