#include "display_ui.h"

#include <Arduino.h>

#include "app_config.h"
#include "board_config.h"

namespace wavear {
namespace ui {

bool DisplayUi::begin() {
    // Taslak: Waveshare ESP32_Display_Panel + LVGL baslatma buraya gelecek.
    // Uretici 09_lvgl_Porting ornegi WAVEAR icinde adapte edilecek.
    Serial.println("[WAVEAR] DisplayUi: LVGL henuz baglanmadi (taslak)");
    ready_ = true;
    return ready_;
}

void DisplayUi::setStartCallback(StartCallback cb) {
    onStart_ = std::move(cb);
}

void DisplayUi::update(const char* stateText, float promille, float voltage, float tempC, float humidityPct) {
    if (!ready_) {
        return;
    }

    Serial.printf(
        "[WAVEAR] durum=%s promil=%.2f V=%.3f T=%.1f H=%.1f\n",
        stateText,
        promille,
        voltage,
        tempC,
        humidityPct);

    (void)onStart_;
    (void)WAVEAR_DISCLAIMER;
    (void)WAVEAR_LCD_WIDTH;
    (void)WAVEAR_LCD_HEIGHT;
}

}  // namespace ui
}  // namespace wavear
