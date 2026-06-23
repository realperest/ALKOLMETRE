#pragma once

/**
 * Waveshare ESP32-S3-Touch-LCD-7 (SAMM Market ayni sinif kart)
 * Pin tanimlari: arduino-esp32 variant waveshare_esp32_s3_touch_lcd_7
 */

#define WAVEAR_BOARD_NAME "Waveshare ESP32-S3-Touch-LCD-7"

// Dokunmatik GT911 (kart uzerinde, harici sensor hattindan ayri)
#define WAVEAR_TOUCH_SDA 8
#define WAVEAR_TOUCH_SCL 9
#define WAVEAR_TOUCH_INT 4

// Harici sensor modulleri (ADS1115, BME280) - ortak I2C hatti
#define WAVEAR_SENSOR_SDA 11
#define WAVEAR_SENSOR_SCL 10
#define WAVEAR_I2C_FREQ_HZ 400000

// I2C adresleri (jumpere gore degisebilir)
#define WAVEAR_ADS1115_ADDR 0x48
#define WAVEAR_BME280_ADDR 0x76

// ADS1115 kanal: MQ-3 analog cikis
#define WAVEAR_MQ3_ADS_CHANNEL 0

// Ekran
#define WAVEAR_LCD_WIDTH 800
#define WAVEAR_LCD_HEIGHT 480
