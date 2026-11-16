#pragma once

#ifndef BOSS_STEPPER
#define BOSS_STEPPER

#define SINGLE_STEP_DELAY_US 1000
#define MULTI_STEP_DELAY_US 10000

class BossStepper {
    public:
    BossStepper(int newStepPin, int newDirPin);

    ~BossStepper();

    int getPos();

    void stepCW();
    void stepCCW();

    bool stepTo(int16_t newPos);

    void home();

    private:
    
    uint8_t stepPin;
    uint8_t dirPin;

    int16_t pos;

    bool isHome;

};

#endif