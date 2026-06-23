#include <Arduino.h>

#include "app_config.h"
#include "app_controller.h"
#include "display_ui.h"

using wavear::app::AppController;
using wavear::ui::DisplayUi;

static AppController gApp;
static DisplayUi gUi;

void setup() {
    Serial.begin(115200);
    delay(500);
    Serial.printf("\n[WAVEAR] %s v%s\n", WAVEAR_APP_NAME, WAVEAR_FIRMWARE_VERSION);
    Serial.println(WAVEAR_DISCLAIMER);

    if (!gUi.begin()) {
        Serial.println("[WAVEAR] Ekran baslatilamadi");
    }

    gUi.setStartCallback([]() { gApp.requestStartMeasurement(); });

    if (!gApp.begin()) {
        Serial.println("[WAVEAR] Uygulama veya sensorler baslatilamadi");
    }
}

void loop() {
    gApp.tick();

    const auto& result = gApp.lastResult();
    gUi.update(
        gApp.stateLabel(),
        result.promille,
        result.rawVoltage,
        result.temperatureC,
        result.humidityPct);

    delay(50);
}
