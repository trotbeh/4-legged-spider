# Firmware

4 Legged Spider (with a face) — 8 MG90S servo, ESP32, OLED, PS5 kumanda.

## Kurulum

Bu kod Bluepad32 kullanır. Normal ESP32 kartı ile derlenmez.

1. Arduino IDE → File → Preferences → **Additional boards manager URLs**:
```
https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
https://raw.githubusercontent.com/ricardoquesada/esp32-arduino-lib-builder/master/bluepad32_files/package_esp32_bluepad32_index.json
```
2. Boards Manager → **esp32** ve **esp32_bluepad32** paketlerini kur.
3. Kart seç: **ESP32 Dev Module** (esp32_bluepad32 paketinin altındaki).
4. Kütüphaneler:
   - `ESP32Servo`
   - `Adafruit SSD1306`
   - `Adafruit GFX Library`
5. `quadruped/quadruped.ino` dosyasını aç ve yükle.

## PS5 kumanda bağlama

1. Robotu aç.
2. Kumandada **PS** tuşu ile **Create** tuşuna birlikte bas, ışık yanıp sönene kadar tut.
3. Robot kumandayı kendi bulur. Ekranda `pad` yazar.

Bağlanmazsa kodu tekrar yükle. Kod `forgetBluetoothKeys()` çağırıyor, eski eşleşmeler silinir.

## Kontrol

| Hareket | Tuş |
|---|---|
| İleri | Sol kol yukarı |
| Geri | Sol kol aşağı |
| Sola dön | Sol kol sol |
| Sağa dön | Sol kol sağ |
| Dur | Kolu bırak |

Kol ortada iken robot durur.

## Pinler

| Bacak | Kalça | Diz |
|---|---|---|
| 0 ön sol | 13 | 12 |
| 1 ön sağ | 14 | 27 |
| 2 arka sol | 26 | 25 |
| 3 arka sağ | 33 | 32 |

Ekran: SDA 21, SCL 22.

## Ayar

- `HIP_TRIM` / `KNEE_TRIM`: her servo için -20..+20.
- `SWING_MS`, `PUSH_MS`: adım hızı.
- `REACH`: adım boyu.
- `LIFT`: bacak kaldırma.
- `DEADZONE`: kol ölü bölgesi.

## İlk test

1. Robotu havaya kaldır, güç ver.
2. Tüm bacaklar 90 derecede durmalı.
3. Bir bacak ters gidiyorsa `HIP_DIR` veya `KNEE_DIR` işaretini çevir.
4. Kumandayı bağla, kolu iterek dene.
5. Sonra yere koy.

## Not

Kod derlendi: %57 flash, %26 RAM (esp32_bluepad32 kartı ile). Robota yüklemedim.
