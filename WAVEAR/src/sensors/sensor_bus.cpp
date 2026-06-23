#include "sensor_bus.h"

#include <Wire.h>

#include "board_config.h"

namespace wavear {
namespace sensors {

bool SensorBus::begin() {
    Wire.begin(WAVEAR_SENSOR_SDA, WAVEAR_SENSOR_SCL, WAVEAR_I2C_FREQ_HZ);
    return true;
}

}  // namespace sensors
}  // namespace wavear
