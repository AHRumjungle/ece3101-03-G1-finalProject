#ifndef ULTRASONIC_H
#define ULTRASONIC_H

#include <stdint.h>

/*
 * HC-SR04 connections:
 * TRIG -> RA0
 * ECHO -> RA1
 *
 * This library uses Timer1 and assumes a 16 MHz PIC clock.
 */

/* Configure the sensor pins and Timer1 */
void Ultrasonic_Init(void);

/*
 * Measure distance in centimeters.
 *
 * Returns:
 *   Distance in cm: valid measurement
 *   -1: no valid echo or measurement outside the expected range
 */
int16_t Ultrasonic_ReadDistance(void);

#endif
