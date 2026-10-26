#include <xc.h>
#include "PIC18F46K22-Config.h"

#include "stepper.h"

#define _XTAL_FREQ 16000000UL   // 16 MHz HFINTOSC

#define SCAN_TIME 100 //In ms


int main(){
    OSCCON = 0b01110000; //16 MHz HFINTOSC
    OSCTUNE = 0b00000000;

    initStepper();
    homeStepper();

    __delay_ms(500);


    //Basic stepper sequance in main loop. To be replaced
    while(1) {
        stepTo(200);

        __delay_ms(SCAN_TIME * 2);

        for(int i = getPos(); i >= 0; i = i - 10){
            stepTo(i);
            __delay_ms(SCAN_TIME);
        }

        __delay_ms(SCAN_TIME * 2);

    }

    return 0;
}
