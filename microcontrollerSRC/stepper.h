#include <xc.h>

#ifndef STEPPER_H
#define STEPPER_H


#define STEPPER_STEP_PIN_TRIS TRISDbits.RD0
#define STEPPER_STEP_PIN LATDbits.LATD0

#define STEPPER_DIR_PIN_TRIS TRISDbits.RD1
#define STEPPER_DIR_PIN LATDbits.LATD1

#define STEPPER_LIMIT_PIN_TRIS TRISDbits.RD2
#define STEPPER_LIMIT_PIN LATDbits.LATD2

#define STEPPER_STEPS_PER_ROTATION 200 //At 1.80 deg per step. Microsteeping divides this by 2,4,8,..


//Following in US
#define STEPPER_NORMAL_COUNTER 5000
#define STEPPER_HOME_COUNTER_CORSE 5000
#define STEPPER_HOME_COUNTER_FINE 20000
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