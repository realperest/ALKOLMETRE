#pragma once

#include <Arduino.h>

namespace wavear {
namespace sensors {

class SensorBus {
public:
    static bool begin();
};

}  // namespace sensors
}  // namespace wavear
