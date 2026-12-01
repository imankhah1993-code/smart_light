
#include "ShiftRegister.h"
#include "LedController.h"
#include "UltrasonicSensor.h"

// -------------------------------
// Hardware configuration
// -------------------------------

namespace Pins
{
    constexpr uint8_t DATA  = 25;
    constexpr uint8_t CLOCK = 26;
    constexpr uint8_t LATCH = 27;

    constexpr uint8_t TRIGGER = 33;
    constexpr uint8_t ECHO    = 32;
}

// -------------------------------
// Application configuration
// -------------------------------

namespace Config
{
    constexpr float DETECTION_DISTANCE_CM = 20.0f;

    constexpr unsigned long SENSOR_INTERVAL_MS = 60;
}

// -------------------------------
// Hardware objects
// -------------------------------

ShiftRegister shiftRegister(
    Pins::DATA,
    Pins::CLOCK,
    Pins::LATCH
);

LedController ledController(shiftRegister);

UltrasonicSensor ultrasonicSensor(
    Pins::TRIGGER,
    Pins::ECHO
);

// -------------------------------
// Application state
// -------------------------------

unsigned long lastMeasurement = 0;

bool objectDetected = false;

// -------------------------------
// Arduino setup
// -------------------------------

void setup()
{
    Serial.begin(9600);

    shiftRegister.begin();
    ledController.begin();

    ultrasonicSensor.begin();

    ledController.allOff();

    Serial.println("Ultrasonic LED Controller started");
}

// -------------------------------
// Main application loop
// -------------------------------

void loop()
{
    unsigned long currentTime = millis();

    if (currentTime - lastMeasurement >=
        Config::SENSOR_INTERVAL_MS)
    {
        lastMeasurement = currentTime;

        float distance =
            ultrasonicSensor.readDistanceCm();

        // Check whether an object is detected.
        objectDetected =
            (distance >= 0.0f &&
             distance <= Config::DETECTION_DISTANCE_CM);

        // Control all LEDs.
        if (objectDetected)
        {
            ledController.allOn();
        }
        else
        {
            ledController.allOff();
        }

        // Display distance in Serial Monitor.
        Serial.print("Distance: ");

        if (distance < 0.0f)
        {
            Serial.println("No echo detected");
        }
        else
        {
            Serial.print(distance);
            Serial.println(" cm");
        }

        Serial.print("Object detected: ");
        Serial.println(objectDetected ? "YES" : "NO");
    }
}
