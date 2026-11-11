#include <xc.h>
#include <stdint.h>
#include "PIC18F46K22-Config.h"

#include "stepper.h"
#include "ultrasonic.h"

#define _XTAL_FREQ 16000000UL   // 16 MHz HFINTOSC

#define SCAN_TIME 100           //In ms
#define MAX_DISTANCE_CM 100     // Sets maximum distance of detection to 100cm for now
#define MAX_DETECTIONS 50       // Sets maximum detections per sweep to 50 detections for now

// Store the detected object's information
int16_t detectedDistances[MAX_DETECTIONS];
int16_t detectedPositions[MAX_DETECTIONS];

uint8_t detectionCount = 0;

void scanPosition(int16_t position)
{
    int16_t distance;

    // Read ultrasonic sensor
    distance = Ultrasonic_ReadDistance();

    // Record valid distances from 0 to 100 cm
    if (distance >= 0 && distance <= MAX_DISTANCE_CM)
    {
        if (detectionCount < MAX_DETECTIONS)
        {
            detectedDistances[detectionCount] = distance;
            detectedPositions[detectionCount] = position;

            detectionCount++;
        }
    }
}

int main(){
    OSCCON = 0b01110000; //16 MHz HFINTOSC
    OSCTUNE = 0b00000000;

    ANSELD = 0;

    initStepper();
    homeStepper();

    __delay_ms(500);


    //Basic stepper sequance in main loop. To be replaced
    while(1) {
        stepTo(-50);

        __delay_ms(SCAN_TIME * 2);

        stepTo(50);

        __delay_ms(SCAN_TIME * 2);

        stepTo(0);

        __delay_ms(SCAN_TIME * 8);
    }

    return 0;
}
