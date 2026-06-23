#include "bme280_sensor.h"

#include <Adafruit_BME280.h>
#include <Wire.h>

#include "board_config.h"

namespace wavear {
namespace sensors {

static Adafruit_BME280 bme;

bool Bme280Sensor::begin() {
    if (!bme.begin(WAVEAR_BME280_ADDR)) {
        if (!bme.begin(0x77)) {
            return false;
        }
    }
    bme.setSampling(
        Adafruit_BME280::MODE_NORMAL,
        Adafruit_BME280::SAMPLING_X2,
        Adafruit_BME280::SAMPLING_X16,
        Adafruit_BME280::SAMPLING_X1,
        Adafruit_BME280::FILTER_X4,
        Adafruit_BME280::STANDBY_MS_0_5);
    ready_ = true;
    return true;
}

EnvironmentReading Bme280Sensor::read() {
    EnvironmentReading out{};
    if (!ready_) {
        return out;
    }
    out.temperatureC = bme.readTemperature();
    out.humidityPct = bme.readHumidity();
    out.pressureHpa = bme.readPressure() / 100.0f;
    out.valid = !isnan(out.temperatureC) && !isnan(out.humidityPct);
    return out;
}

}  // namespace sensors
}  // namespace wavear
