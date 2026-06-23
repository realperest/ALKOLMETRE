#include "mq3_sensor.h"

#include <Adafruit_ADS1X15.h>
#include <Wire.h>

#include "app_config.h"
#include "board_config.h"

namespace wavear {
namespace sensors {

static Adafruit_ADS1115 ads;

bool Mq3Sensor::begin() {
    if (!ads.begin(WAVEAR_ADS1115_ADDR)) {
        return false;
    }
    ads.setGain(GAIN_ONE);
    ready_ = true;
    return true;
}

Mq3Reading Mq3Sensor::read() {
    Mq3Reading out{};
    if (!ready_) {
        return out;
    }
    out.raw = ads.readADC_SingleEnded(WAVEAR_MQ3_ADS_CHANNEL);
    out.voltage = ads.computeVolts(out.raw);
    out.valid = true;
    return out;
}

}  // namespace sensors
}  // namespace wavear
