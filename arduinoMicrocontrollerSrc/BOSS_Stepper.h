#pragma once

#ifndef BOSS_STEPPER
#define BOSS_STEPPER

#define SINGLE_STEP_DELAY_US 1000
#define MULTI_STEP_DELAY_US 5000

#define HOME_OFFSET 474

class BossStepper {
    public:
    BossStepper(uint8_t newStepPin, uint8_t newDirPin, uint8_t newHomePin);

    ~BossStepper();

    int16_t getPos();

    void stepCW();
    void stepCCW();

    bool stepTo(int16_t newPos);

    //Returns True if homed
    bool home();

    private:
    
    uint8_t stepPin;
    uint8_t dirPin;
    uint8_t homePin;

    int16_t pos;

    bool isHome;

};

#endif