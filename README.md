# fiko-esp32-prototype
ESP32 (ESP-32S) ve 0.96" I2C OLED ekran kullanılarak geliştirilmiş, butonlu, çok sayfalı arayüz prototipi.

## Devre Bağlantı Şeması

![Devre Bağlantı Şeması](circuit_diagram.png)

## Pinout (Bağlantı Tablosu)

| Bileşen Pini | ESP32 Pini | Açıklama |
| :--- | :--- | :--- |
| OLED `VDD` | `3V3` | 3.3V Güç Beslemesi |
| OLED `GND` | `GND` | Ortak Toprak |
| OLED `SCK/SCL` | `GPIO 22` | I2C Saat Hattı |
| OLED `SDA` | `GPIO 21` | I2C Veri Hattı |
| Pushbutton (1. Bacak) | `GPIO 15` | Dahili Pull-Up Girişi |
| Pushbutton (2. Bacak) | `GND` | Ortak Toprak |

## Gerçek Donanım Prototipi

| Sayfa 1/3 (Açılış Ekranı) | Sayfa 2/3 (Prototip Tanıtımı) |
| :---: | :---: |
| ![Prototip 1](prototype_photo.jpg.jpeg) | ![Prototip 2](prototype_2.jpg.jpeg) |
