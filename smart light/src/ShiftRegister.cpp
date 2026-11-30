
#include "ShiftRegister.h"

ShiftRegister::ShiftRegister(uint8_t dataPin,
                             uint8_t clockPin,
                             uint8_t latchPin)
    : _dataPin(dataPin),
      _clockPin(clockPin),
      _latchPin(latchPin)
{
}

void ShiftRegister::begin()
{
    pinMode(_dataPin, OUTPUT);
    pinMode(_clockPin, OUTPUT);
    pinMode(_latchPin, OUTPUT);

    digitalWrite(_dataPin, LOW);
    digitalWrite(_clockPin, LOW);
    digitalWrite(_latchPin, LOW);

    clear();
}

void ShiftRegister::write(uint8_t value)
{
    // Prevent outputs from changing during transmission.
    digitalWrite(_latchPin, LOW);

    // Send 8 bits, starting with the most significant bit.
    for (int8_t bit = 7; bit >= 0; --bit)
    {
        bool bitValue = (value >> bit) & 0x01;

        shiftOutBit(bitValue);
    }

    // Update all outputs simultaneously.
    digitalWrite(_latchPin, HIGH);
}

void ShiftRegister::shiftOutBit(bool bit)
{
    digitalWrite(_clockPin, LOW);

    digitalWrite(_dataPin, bit ? HIGH : LOW);

    digitalWrite(_clockPin, HIGH);
}

void ShiftRegister::clear()
{
    write(0x00);
}
