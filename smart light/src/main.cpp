
#include "ShiftRegister.h"
#include "LedController.h"

// Hardware configuration
constexpr uint8_t DATA_PIN  = 25;
constexpr uint8_t CLOCK_PIN = 26;
constexpr uint8_t LATCH_PIN = 27;

// Create hardware objects
ShiftRegister shiftRegister(
    DATA_PIN,
    CLOCK_PIN,
    LATCH_PIN
);

LedController ledController(shiftRegister);

void setup()
{
    shiftRegister.begin();
    //ledController.begin();

    ledController.allOn();
}

void loop()
{
    // Animation 1: Running LED
    //ledController.runningLight(150);

    // Animation 2: Alternating LEDs
    //ledController.alternating(300);

    // Animation 3: Binary counter
    //ledController.binaryCounter(100);

    // Turn all LEDs on
    //ledController.allOn();
    //delay(500);

    // Turn all LEDs off
    //ledController.allOff();
    //delay(500);
}
