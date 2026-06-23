# WAVEAR

Waveshare / SAMM **ESP32-S3-Touch-LCD-7** karti icin bagimsiz Arduino (C++) alkolmetre denemesi.

## Donanim

- Kart: ESP32-S3-Touch-LCD-7 (7" 800x480, GT911 dokunmatik)
- MQ-3 modulu (5V besleme, analog cikis)
- ADS1115 (I2C, kanal A0)
- BME280 (I2C, ortam kompanzasyonu)

Harici sensor I2C: SDA GPIO 11, SCL GPIO 10.

## Klasor yapisi

```
WAVEAR/
  platformio.ini      # Arduino framework, ESP32-S3
  partitions/         # OTA icin partition tablosu
  include/            # board ve uygulama sabitleri
  src/
    main.cpp
    app/              # durum makinesi, promil hesabi
    sensors/          # ADS1115, BME280, MQ-3
    ui/               # LVGL arayuz (taslak)
  docs/
```

## Gelistirme

1. PlatformIO veya Arduino IDE 2.x + ESP32 paketi (3.x)
2. Board: `Waveshare ESP32-S3-Touch-LCD-7` (Arduino IDE) veya `esp32-s3-devkitc-1` (PIO taslak)
3. Waveshare ornek paketinden `ESP32_Display_Panel` ve LVGL port dosyalari bu klasore kopyalanacak

## Not

Bu klasor diger denemelerle (CROWAR, CROWPY, WAVEPY) kod paylasmaz.
