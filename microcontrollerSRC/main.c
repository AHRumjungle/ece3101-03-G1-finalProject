#include <xc8.h>
#include "PIC18F46K22-Config.h"

#define XTAL_FREQ 16000000UL   // 16 MHz HFINTOSC


int main(){
    OSCCON = 0b01110000; //16 MHz HFINTOSC
    OSCTUNE = 0b00000000;

    while(1) {
        
    }

    return 0;
}
