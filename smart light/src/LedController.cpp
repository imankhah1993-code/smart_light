
#include "LedController.h"
#include <Arduino.h>

LedController::LedController(ShiftRegister& shiftRegister)
    : _shiftRegister(shiftRegister)
{
}

void LedController::begin()
{
    _shiftRegister.clear();
}

void LedController::allOn()
{
    _shiftRegister.write(0xFF);
}

void LedController::allOff()
{
    _shiftRegister.write(0x00);
}

void LedController::runningLight(uint16_t delayTime)
{
    for (uint8_t i = 0; i < 8; ++i)
    {
        uint8_t pattern = (1U << i);

        _shiftRegister.write(pattern);

        delay(delayTime);
    }
}

void LedController::alternating(uint16_t delayTime)
{
    _shiftRegister.write(0b10101010);
    delay(delayTime);

    _shiftRegister.write(0b01010101);
    delay(delayTime);
}

void LedController::binaryCounter(uint16_t delayTime)
{
    for (uint16_t i = 0; i <= 255; ++i)
    {
        _shiftRegister.write(static_cast<uint8_t>(i));

        delay(delayTime);
    }
}
