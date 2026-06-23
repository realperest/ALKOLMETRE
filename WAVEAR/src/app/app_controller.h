#pragma once

#include <Arduino.h>

#include "bme280_sensor.h"
#include "mq3_sensor.h"

namespace wavear {
namespace app {

enum class AppState {
    Boot,
    WarmingUp,
    Ready,
    Measuring,
    Result,
    Purging,
    Error
};

struct MeasurementResult {
    float promille;
    float rawVoltage;
    float temperatureC;
    float humidityPct;
    bool valid;
};

class AppController {
public:
    bool begin();
    void tick();

    AppState state() const { return state_; }
    const MeasurementResult& lastResult() const { return lastResult_; }
    const char* stateLabel() const;

    void requestStartMeasurement();

private:
    void setState(AppState next);
    float voltageToPromille(float voltage, float tempC, float humidityPct) const;

    sensors::Mq3Sensor mq3_;
    sensors::Bme280Sensor bme_;

    AppState state_;
    uint32_t stateEnteredMs_;
    MeasurementResult lastResult_;
    bool measureRequested_;
};

}  // namespace app
}  // namespace wavear
