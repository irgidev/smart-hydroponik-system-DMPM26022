# IoT Hydroponics Monitoring System (ESP32 & Blynk)

DMPM26022 - Smart Hydroponik System
Team 4 P1 - Internet of Things
Irgi Setiawan - M0405241018
Ayunda Nugraheni K - M0405241024
Shabrina Ramadhani K.J. - M0405241053

Proyek ini adalah sistem pemantauan (monitoring) kualitas air pada sistem hidroponik secara otomatis berbasis IoT (Internet of Things) menggunakan mikrokontroler **ESP32** dan platform **Blynk**. Sistem ini mengukur suhu air menggunakan sensor **DS18B20** dan tingkat kepekatan nutrisi menggunakan sensor **TDS (Total Dissolved Solids)**.

## 🚀 Fitur Utama
- **Monitoring Real-time**: Memantau suhu air dan nilai kepekatan TDS secara langsung melalui aplikasi atau dashboard Blynk Cloud.
- **Display Lokal**: Menampilkan data pembacaan sensor secara langsung pada Layar LCD 16x2 dengan modul I2C.
- **Konektivitas Cloud**: Data dikirim secara berkala (setiap 2 detik) ke Blynk IoT Cloud via jaringan WiFi tanpa memblokir jalannya program utama (*non-blocking timer*).
- **Sistem Proteksi**: Dilengkapi notifikasi di Serial Monitor dan LCD jika sensor suhu mengalami kegagalan pembacaan (*disconnected*).

## 🛠️ Komponen Perangkat Keras (Hardware)
1. **ESP32 Development Board**
2. **Sensor Suhu Air DS18B20** (Waterproof)
3. **Sensor TDS** (Total Dissolved Solids)
4. **LCD Display 16x2 dengan Modul I2C**
5. Resistor 4.7k Ohm (sebagai pull-up untuk DS18B20)
6. Kabel Jumper & Breadboard
7. Sumber Daya (Power Supply / Kabel USB) untuk ESP32

## 📌 Pin Out & Skema Koneksi
| Komponen | Pin Sensor | Pin ESP32 | Keterangan |
|---|---|---|---|
| **DS18B20 (Suhu)** | Data | GPIO 2 | Jalur Komunikasi OneWire |
| **TDS Sensor** | Analog Out | GPIO 34 | Input Analog (ADC) |
| **LCD 16x2 I2C** | SDA | GPIO 21 | Data I2C |
| | SCL | GPIO 22 | Clock I2C |
| | VCC | 5V / 3.3V | Tegangan Input |
| | GND | GND | Ground |

## 📚 Library yang Dibutuhkan
Sebelum melakukan *compile* dan *upload* kode, pastikan Anda telah menginstal beberapa library berikut melalui *Library Manager* di Arduino IDE:
- `Blynk` (oleh Volodymyr Shymanskyy)
- `LiquidCrystal_I2C` (oleh Frank de Brabander)
- `OneWire` (oleh Paul Stoffregen)
- `DallasTemperature` (oleh Miles Burton)

## ⚙️ Pengaturan Konfigurasi Kode
Di dalam kode program, pastikan Anda menyesuaikan kredensial berikut agar ESP32 dapat terhubung ke cloud Blynk dan WiFi Anda:

```cpp
#define BLYNK_TEMPLATE_ID "TMPL64P1e0hyR"
#define BLYNK_TEMPLATE_NAME "IoT Hydroponik"
#define BLYNK_AUTH_TOKEN "k2H5FWvzrwPtJ67LUBKOE36mM9-pHu7F"

char ssid[] = "coldspot";
char pass[] = "angka1sampai8";
