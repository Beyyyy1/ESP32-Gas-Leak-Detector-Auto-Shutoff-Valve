# 🔥 ESP32 Gas Leak Detector with Auto Shut-off Valve

Projek pengesan kebocoran gas berasaskan ESP32 dan sensor MQ-2. Bila bacaan gas melebihi had, servo menutup injap secara automatik, LED menyala dan buzzer berbunyi. Bacaan dipaparkan pada skrin OLED.

> ⚠️ **Amaran:** Ini ialah **prototaip pembelajaran**, bukan pengganti alat pengesan gas yang diluluskan. Sensor MQ-2 perlu dikalibrasi dan tidak boleh dijadikan satu-satunya perlindungan kebocoran gas sebenar.

## ✨ Ciri-ciri

- Pengesanan gas dan asap menggunakan sensor MQ-2
- Paparan bacaan dan bar paras gas pada OLED
- Servo menutup injap secara automatik apabila gas melebihi had
- Amaran melalui LED dan buzzer
- Injap dibuka semula secara automatik apabila keadaan selamat
- Mod deep sleep untuk jimat kuasa (aktif 5 minit, tidur 30 saat)
- Pemanasan sensor 10 saat semasa permulaan

## 🔧 Komponen

| Komponen | Kuantiti |
|----------|----------|
| ESP32 Dev Board | 1 |
| Sensor gas MQ-2 | 1 |
| OLED SSD1306 128x64 I2C | 1 |
| Servo motor (contoh SG90) | 1 |
| Passive buzzer | 1 |
| LED | 1 |
| Perintang 220Ω (untuk LED) | 1 |
| Wayar jumper | Secukupnya |
| Kabel USB | 1 |

## 🔌 Sambungan Wayar

| Komponen | Pin ESP32 |
|----------|-----------|
| MQ-2 AO (analog) | GPIO 34 |
| MQ-2 VCC | 5V (VIN) |
| MQ-2 GND | GND |
| Buzzer (+) | GPIO 25 |
| Buzzer (-) | GND |
| LED (+) melalui perintang | GPIO 4 |
| LED (-) | GND |
| Servo signal | GPIO 18 |
| Servo VCC | 5V |
| Servo GND | GND |
| OLED SDA | GPIO 21 |
| OLED SCL | GPIO 22 |
| OLED VCC | 3.3V |
| OLED GND | GND |

> **Nota:** Output AO sensor MQ-2 boleh mencapai 5V, tetapi pin ADC ESP32 hanya tahan 3.3V. Gunakan pembahagi voltan (voltage divider) pada talian AO untuk melindungi ESP32. Pastikan semua GND disambung bersama.

## 📚 Library Diperlukan

Pasang melalui Arduino IDE (Sketch > Include Library > Manage Libraries):

- Adafruit SSD1306
- Adafruit GFX Library
- ESP32Servo

Library `Wire` dan `esp_sleep` sudah termasuk dalam ESP32 board package.

## 🚀 Cara Guna

1. Clone atau muat turun repository ini.
2. Buka fail `Mq2Sensor.ino` dalam Arduino IDE.
3. Pasang ESP32 board package (Boards Manager) dan library di atas.
4. Pilih board **ESP32 Dev Module** dan port yang betul.
5. Klik **Upload**.
6. Tunggu pemanasan sensor 10 saat, kemudian sistem mula memantau gas.

## ⚙️ Tetapan Boleh Diubah

Dalam kod, kau boleh laraskan nilai berikut:

| Pemboleh ubah | Nilai asal | Fungsi |
|---------------|-----------|--------|
| `gasThreshold` | 1800 | Had bacaan untuk mencetuskan amaran |
| `SLEEP_DURATION_SEC` | 30 | Tempoh deep sleep (saat) |
| `ACTIVE_DURATION_MS` | 5 minit | Tempoh sistem aktif sebelum tidur |
| `VALVE_OPEN_ANGLE` | 0 | Sudut servo injap terbuka |
| `VALVE_CLOSED_ANGLE` | 90 | Sudut servo injap tertutup |

## 🧠 Cara Ia Berfungsi

1. Sistem bermula dan memanaskan sensor MQ-2 selama 10 saat.
2. Sensor dibaca secara berterusan dan dipaparkan pada OLED.
3. Jika bacaan lebih tinggi daripada `gasThreshold`, servo menutup injap, LED menyala dan buzzer berbunyi. Paparan menunjukkan **AMARAN! INJAP TUTUP!**
4. Jika bacaan kembali normal, injap dibuka semula dan paparan menunjukkan **STATUS: SELAMAT**.
5. Selepas 5 minit, ESP32 masuk deep sleep selama 30 saat, kemudian bangun semula.

## 🔮 Cadangan Penambahbaikan

- Tambah sambungan WiFi dan notifikasi (Telegram / Arduino Cloud)
- Kalibrasi sensor mengikut jenis gas
- Tambah butang reset manual untuk injap
- Casing 3D print

## 📸 Gambar

![Hasil projek](gambar/hasil.jpg)

## 📄 Lesen

Projek ini menggunakan lesen MIT. Lihat fail [LICENSE](LICENSE) untuk maklumat lanjut.

## 👤 Pembuat

[Beyyyy1](https://github.com/Beyyyy1)
