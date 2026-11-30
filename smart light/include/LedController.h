
#ifndef LED_CONTROLLER_H
#define LED_CONTROLLER_H

#include "ShiftRegister.h"
#include <stdint.h>

class LedController
{
public:
    explicit LedController(ShiftRegister& shiftRegister);

    void begin();

    void allOn();
    void allOff();

    void runningLight(uint16_t delayTime);
    void alternating(uint16_t delayTime);
    void binaryCounter(uint16_t delayTime);

private:
    ShiftRegister& _shiftRegister;
};

#endif
