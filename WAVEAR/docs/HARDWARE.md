# WAVEAR Donanim Notlari

## Kart

- Model: Waveshare ESP32-S3-Touch-LCD-7 (SAMM Market esdegeri)
- Wiki: https://www.waveshare.com/wiki/ESP32-S3-Touch-LCD-7
- Dokunmatik: GT911, I2C SDA=8, SCL=9, INT=4

## Sensor baglantisi (taslak)

| Modul    | Baglanti                          |
|----------|-----------------------------------|
| MQ-3     | VCC 5V, GND, AOUT -> ADS1115 A0  |
| ADS1115  | VCC 3.3V, GND, SDA 11, SCL 10     |
| BME280   | VCC 3.3V, GND, SDA 11, SCL 10     |

MQ-3 isitici 5V gerektirir; ESP32 3.3V pininden beslenmemelidir.

## Sonraki adimlar

1. Waveshare `09_lvgl_Porting` ornegini WAVEAR `src/ui/` altina adapte et
2. MQ-3 kalibrasyon verisi topla
3. HTTPS OTA iskeleti ekle
