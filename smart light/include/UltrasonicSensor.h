
#ifndef ULTRASONIC_SENSOR_H
#define ULTRASONIC_SENSOR_H

#include <Arduino.h>
#include <stdint.h>

class UltrasonicSensor
{
public:
    UltrasonicSensor(uint8_t triggerPin,
                     uint8_t echoPin);

    void begin();

    float readDistanceCm();

private:
    uint8_t _triggerPin;
    uint8_t _echoPin;

    static constexpr unsigned long ECHO_TIMEOUT_US = 30000UL;
};

#endif
