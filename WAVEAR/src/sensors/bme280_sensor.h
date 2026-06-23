#pragma once

#include <Arduino.h>

namespace wavear {
namespace sensors {

struct EnvironmentReading {
    float temperatureC;
    float humidityPct;
    float pressureHpa;
    bool valid;
};

class Bme280Sensor {
public:
    bool begin();
    EnvironmentReading read();

private:
    bool ready_;
};

}  // namespace sensors
}  // namespace wavear
