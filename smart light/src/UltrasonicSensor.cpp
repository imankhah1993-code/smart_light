
#include "UltrasonicSensor.h"

UltrasonicSensor::UltrasonicSensor(uint8_t triggerPin,
                                   uint8_t echoPin)
    : _triggerPin(triggerPin),
      _echoPin(echoPin)
{
}

void UltrasonicSensor::begin()
{
    pinMode(_triggerPin, OUTPUT);
    pinMode(_echoPin, INPUT);

    digitalWrite(_triggerPin, LOW);
}

float UltrasonicSensor::readDistanceCm()
{
    // Make sure the trigger starts LOW.
    digitalWrite(_triggerPin, LOW);
    delayMicroseconds(2);

    // Send a 10 microsecond trigger pulse.
    digitalWrite(_triggerPin, HIGH);
    delayMicroseconds(10);
    digitalWrite(_triggerPin, LOW);

    // Measure the duration of the echo pulse.
    unsigned long duration = pulseIn(
        _echoPin,
        HIGH,
        ECHO_TIMEOUT_US
    );

    // Return -1 if no echo was received.
    if (duration == 0)
    {
        return -1.0f;
    }

    // Convert sound travel time into distance.
    constexpr float SOUND_SPEED_CM_PER_US = 0.0343f;

    float distance = (duration * SOUND_SPEED_CM_PER_US) / 2.0f;

    return distance;
}
