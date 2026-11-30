
#ifndef SHIFT_REGISTER_H
#define SHIFT_REGISTER_H

#include <Arduino.h>
#include <stdint.h>

class ShiftRegister
{
public:
    ShiftRegister(uint8_t dataPin,
                  uint8_t clockPin,
                  uint8_t latchPin);

    void begin();
    void write(uint8_t value);
    void clear();

private:
    uint8_t _dataPin;
    uint8_t _clockPin;
    uint8_t _latchPin;

    void shiftOutBit(bool bit);
};

#endif
