#pragma once

#ifndef BOSS_ULTRASONIC
#define BOSS_ULTRASONIC

#define US_TRIGPIN 9
#define US_ECHOPIN 10
#define US_LEDPIN 8
#define US_BUZZERPIN 6

#define US_DECT_DISTANCE 30 // cm

#define US_TIMEOUT_US 10000 //100cm

struct USReturn {
    bool detected;
    float distance;
};

void setupUS();

USReturn sendUSPulse();


#endif