#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <stdint.h>

/*
* Library for Sensor
*
* OUTLINE
* Intialize sensor and pins
* Distance measurements
* Measure pulses
* Calculate distance
* 
*/

/* Set TRIG & ECHO pins */
void Ultrasonic_Init(void);

/* Read distance in cm */
int16_t Ultrasonic_ReadDistance(void);

#endif
