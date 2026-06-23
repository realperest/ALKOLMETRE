#include "app_controller.h"

#include "app_config.h"
#include "sensor_bus.h"

namespace wavear {
namespace app {

bool AppController::begin() {
    state_ = AppState::Boot;
    stateEnteredMs_ = millis();
    lastResult_ = {};
    measureRequested_ = false;

    if (!sensors::SensorBus::begin()) {
        setState(AppState::Error);
        return false;
    }
    if (!mq3_.begin() || !bme_.begin()) {
        setState(AppState::Error);
        return false;
    }

    setState(AppState::WarmingUp);
    return true;
}

void AppController::setState(AppState next) {
    state_ = next;
    stateEnteredMs_ = millis();
}

const char* AppController::stateLabel() const {
    switch (state_) {
        case AppState::Boot:
            return "Baslatiliyor";
        case AppState::WarmingUp:
            return "Sensor isiniyor";
        case AppState::Ready:
            return "Olcume hazir";
        case AppState::Measuring:
            return "Olcum yapiliyor";
        case AppState::Result:
            return "Sonuc";
        case AppState::Purging:
            return "Temizleniyor";
        case AppState::Error:
            return "Hata";
        default:
            return "Bilinmiyor";
    }
}

void AppController::requestStartMeasurement() {
    if (state_ == AppState::Ready) {
        measureRequested_ = true;
    }
}

float AppController::voltageToPromille(float voltage, float tempC, float humidityPct) const {
    (void)tempC;
    (void)humidityPct;
    // Taslak: MQ-3 kalibrasyon egrisi buraya eklenecek
    return voltage * 0.5f;
}

void AppController::tick() {
    const uint32_t now = millis();
    const uint32_t elapsed = now - stateEnteredMs_;

    switch (state_) {
        case AppState::WarmingUp:
            if (elapsed >= WAVEAR_SENSOR_WARMUP_MS) {
                setState(AppState::Ready);
            }
            break;
        case AppState::Ready:
            if (measureRequested_) {
                measureRequested_ = false;
                setState(AppState::Measuring);
            }
            break;
        case AppState::Measuring: {
            const auto env = bme_.read();
            const auto mq = mq3_.read();
            if (mq.valid) {
                lastResult_.rawVoltage = mq.voltage;
                lastResult_.temperatureC = env.temperatureC;
                lastResult_.humidityPct = env.humidityPct;
                lastResult_.promille = voltageToPromille(mq.voltage, env.temperatureC, env.humidityPct);
                lastResult_.valid = true;
            } else {
                lastResult_.valid = false;
            }
            if (elapsed >= WAVEAR_BLOW_MIN_DURATION_MS) {
                setState(lastResult_.valid ? AppState::Result : AppState::Error);
            }
            break;
        }
        case AppState::Result:
            if (elapsed >= 5000) {
                setState(AppState::Purging);
            }
            break;
        case AppState::Purging:
            if (elapsed >= WAVEAR_PURGE_COOLDOWN_MS) {
                setState(AppState::Ready);
            }
            break;
        default:
            break;
    }
}

}  // namespace app
}  // namespace wavear
