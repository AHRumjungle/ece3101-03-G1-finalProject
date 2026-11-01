#include <xc.h>
#include <stdint.h>
#include "ultrasonic.h"

#ifndef _XTAL_FREQ
#define _XTAL_FREQ 16000000UL
#endif

#define TRIG_PIN  LATAbits.LATA0
#define ECHO_PIN  PORTAbits.RA1

void Ultrasonic_Init(void)
{
    /* Set RA0 and RA1 as digital pins */
    ANSELAbits.ANSA0 = 0;
    ANSELAbits.ANSA1 = 0;

    /* TRIG is an output; ECHO is an input */
    TRISAbits.TRISA0 = 0;
    TRISAbits.TRISA1 = 1;

    TRIG_PIN = 0;

    /*
     * Timer1:
     * Clock source = Fosc/4
     * Prescaler = 1:2
     * 16-bit read/write enabled
     * Timer initially off
     *
     * At 16 MHz, each timer count is 0.5 microseconds.
     */
    T1CON = 0x12;
    T1GCON = 0x00;            // Timer1 gate disabled
    PIE1bits.TMR1IE = 0;      // Timer1 interrupt not used
}

int16_t Ultrasonic_ReadDistance(void)
{
    uint8_t lowByte;
    uint8_t highByte;
    uint16_t timerCounts;
    uint16_t distanceCm;

    /*
     * If ECHO is already high, the sensor is not ready
     * or the connection may be incorrect.
     */
    if (ECHO_PIN == 1)
    {
        return -1;
    }

    /* Send a trigger pulse of at least 10 microseconds */
    TRIG_PIN = 0;
    __delay_us(2);

    TRIG_PIN = 1;
    __delay_us(10);
    TRIG_PIN = 0;

    /* Start Timer1 while waiting for ECHO to go high */
    T1CONbits.TMR1ON = 0;
    TMR1H = 0;
    TMR1L = 0;
    PIR1bits.TMR1IF = 0;
    T1CONbits.TMR1ON = 1;

    while (ECHO_PIN == 0)
    {
        /* Stop waiting if Timer1 overflows */
        if (PIR1bits.TMR1IF == 1)
        {
            T1CONbits.TMR1ON = 0;
            return -1;
        }
    }

    /* Reset Timer1 at the start of the ECHO pulse */
    T1CONbits.TMR1ON = 0;
    TMR1H = 0;
    TMR1L = 0;
    PIR1bits.TMR1IF = 0;
    T1CONbits.TMR1ON = 1;

    while (ECHO_PIN == 1)
    {
        /* Stop waiting if ECHO remains high too long */
        if (PIR1bits.TMR1IF == 1)
        {
            T1CONbits.TMR1ON = 0;
            return -1;
        }
    }

    T1CONbits.TMR1ON = 0;

    if (PIR1bits.TMR1IF == 1)
    {
        return -1;
    }

    /*
     * In 16-bit mode, reading TMR1L first captures TMR1H.
     */
    lowByte = TMR1L;
    highByte = TMR1H;

    timerCounts = ((uint16_t)highByte << 8) | lowByte;

    /*
     * Timer count = 0.5 microseconds.
     *
     * Distance in cm is approximately:
     * echo time in microseconds / 58
     *
     * Therefore:
     * distance = timerCounts / 116
     */
    distanceCm = timerCounts / 116U;

    /* Typical HC-SR04 range is approximately 2–400 cm */
    if (distanceCm < 2U || distanceCm > 400U)
    {
        return -1;
    }

    return (int16_t)distanceCm;
}
