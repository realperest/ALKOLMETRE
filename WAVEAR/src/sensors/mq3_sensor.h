#pragma once

#include <Arduino.h>

namespace wavear {
namespace sensors {

struct Mq3Reading {
    int16_t raw;
    float voltage;
    bool valid;
};

class Mq3Sensor {
public:
    bool begin();
    Mq3Reading read();

private:
    bool ready_;
};

}  // namespace sensors
}  // namespace wavear
