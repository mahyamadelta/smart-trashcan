# 🗑️ Smart Trashcan Berbasis ESP32

Tempat sampah yang membuka dan menutup secara otomatis menggunakan sensor ultrasonik HC-SR04, motor servo, dan mikrokontroler ESP32.

![Prototipe Smart Trashcan](images/prototipe.jpg)

## 📑 Daftar Isi

- [Tujuan Pembelajaran](#-tujuan-pembelajaran)
- [Cara Kerja](#-cara-kerja)
- [Alat dan Bahan](#-alat-dan-bahan)
- [Instalasi Arduino IDE](#-instalasi-arduino-ide)
- [Instalasi Driver USB](#-instalasi-driver-usb-cp210x)
- [Skema Rangkaian](#-skema-rangkaian)
- [Kode Program](#-kode-program)
- [Uji Coba](#-uji-coba)
- [Pemecahan Masalah](#-pemecahan-masalah)

## 🎯 Tujuan Pembelajaran

Peserta didik mampu memahami konsep elektronika dasar serta fungsi pin (GPIO dan PWM) pada ESP32 dalam mengolah sistem **input-proses-output**. Melalui proyek ini, peserta didik diharapkan dapat:

1. Merakit rangkaian komponen dasar seperti sensor ultrasonik dan motor servo.
2. Menulis dan mengunggah kode program dengan logika percabangan (`if-else`) untuk mendeteksi objek.
3. Menguji coba dan memperbaiki kendala teknis sederhana pada prototipe tempat sampah otomatis.

## ⚙️ Cara Kerja

| Tahap | Komponen | Fungsi |
|---|---|---|
| Input | Sensor HC-SR04 | Mengukur jarak objek di depan tempat sampah |
| Proses | ESP32 | Menentukan apakah objek berada dalam jarak deteksi |
| Output | Motor servo | Membuka atau menutup tutup tempat sampah |

## 🧰 Alat dan Bahan

- ESP32 DOIT DevKit V1
- Sensor ultrasonik HC-SR04
- Motor servo (misalnya SG90)
- Resistor 1 kΩ dan 2 kΩ
- Breadboard dan kabel jumper
- Kabel USB data
- Laptop dengan Arduino IDE
- Tempat sampah dengan tutup

## 💻 Instalasi Arduino IDE

1. Buka **File > Preferences**.
2. Pada kolom **Additional Boards Manager URLs**, tempel tautan berikut:

   ```
   https://raw.githubusercontent.com/espressif/arduino-esp32/gh-pages/package_esp32_index.json
   ```

3. Buka **Tools > Board > Boards Manager**.
4. Cari `esp32`, pilih yang dibuat oleh **Espressif Systems**, lalu klik **Install**.
5. Pilih board melalui **Tools > Board > ESP32 Arduino > DOIT ESP32 DEVKIT V1**.
6. Buka **Library Manager**, cari `ESP32Servo`, lalu klik **Install**.

## 🔌 Instalasi Driver USB (CP210x)

1. Hubungkan ESP32 ke laptop.
2. Buka **Control Panel > Hardware and Sound > Devices and Printers**. Perangkat dengan tanda seru (⚠️) berarti drivernya belum terpasang.
3. Kunjungi [halaman driver Silicon Labs](https://www.silabs.com/software-and-tools/usb-to-uart-bridge-vcp-drivers).
4. Klik **Download**, pilih **CP210x Universal Windows Driver**, lalu ekstrak file hasil unduhan.
5. Kembali ke Control Panel, klik perangkat tersebut, lalu pilih **Properties > tab Hardware > Properties > Change settings > tab Driver > Update Driver**.
6. Pilih **Browse my computer for drivers**, arahkan ke folder hasil ekstrak, klik **OK**, dan tunggu instalasi selesai.
7. Pastikan tanda seru sudah hilang.

## 🔧 Skema Rangkaian

![Skema Rangkaian](images/skema-rangkaian.jpg)

| Komponen | Pin Komponen | Pin ESP32 | Warna Kabel | Keterangan |
|---|---|---|---|---|
| HC-SR04 | VCC | 5V (VIN) | Merah | Sumber daya 5 V untuk sensor |
| HC-SR04 | TRIG | GPIO 5 | Oranye | Output ESP32 untuk memicu gelombang ultrasonik |
| HC-SR04 | ECHO | GPIO 18 (melalui resistor) | Hijau → Kuning | Input pantulan gelombang melalui pembagi tegangan |
| HC-SR04 | GND | GND (kiri atas) | Hitam | Ground sensor |
| Servo | VCC (tengah) | 5V (VIN) | Merah | Sumber daya 5 V untuk servo |
| Servo | Signal (atas) | GPIO 17 (bertanda TX2) | Kuning | Output PWM untuk mengatur sudut servo |
| Servo | GND (bawah) | GND (kanan bawah) | Hitam | Ground servo |

### Pembagi Tegangan pada ECHO

Pin ECHO mengeluarkan sinyal 5 V, sedangkan GPIO ESP32 bekerja pada 3,3 V.

```
ECHO ──[ 1 kΩ ]──┬── GPIO 18
                 │
               [ 2 kΩ ]
                 │
                GND
```

Tegangan pada GPIO 18 = 5 V × 2 / (1 + 2) ≈ **3,3 V**



### 📏 Cara Kerja Sensor HC-SR04

Sensor HC-SR04 bekerja seperti kelelawar, yaitu mengukur jarak dari pantulan suara.

1. ESP32 mengirim pulsa 10 µs ke pin **TRIG**.
2. Sensor memancarkan gelombang ultrasonik 40 kHz.
3. Gelombang mengenai objek, lalu memantul kembali.
4. Pin **ECHO** bernilai HIGH selama waktu tempuh gelombang pergi dan pulang.

```
           ── gelombang dikirim ──▶
[HC-SR04]                            [Objek]
           ◀── gelombang pantul ───
```

**Rumus**

Kecepatan suara di udara sekitar 343 m/s atau **0,0343 cm/µs**.

```
Jarak (cm) = (waktu (µs) × 0,0343) / 2
```

Hasilnya **dibagi 2** karena waktu yang terukur mencakup perjalanan pergi dan pulang, sedangkan yang dicari hanya jarak ke objek.

**Contoh perhitungan**

Jika pin ECHO bernilai HIGH selama **1160 µs**:

```
Jarak = (1160 × 0,0343) / 2
      = 39,788 / 2
      ≈ 19,9 cm
```

Karena 19,9 cm kurang dari batas deteksi 20 cm, servo akan **membuka** tutup tempat sampah.

## 🧪 Uji Coba

1. Klik **Upload** pada Arduino IDE. Jika muncul `Connecting...` terus-menerus, tahan tombol **BOOT** pada ESP32 sampai proses unggah dimulai.
2. Buka **Serial Monitor** dan atur baud rate ke **115200**.
3. Dekatkan tangan ke sensor (kurang dari 20 cm). Tutup harus terbuka.
4. Jauhkan tangan. Tutup harus menutup kembali setelah sekitar 3 detik.

## 🛠️ Pemecahan Masalah

| Masalah | Solusi |
|---|---|
| Port tidak muncul | Gunakan kabel USB data, lalu periksa driver. Sebagian board memakai chip CH340 sehingga memerlukan driver CH340. |
| `ESP32Servo.h: No such file` | Pasang library `ESP32Servo`. |
| Jarak selalu 0 cm | Periksa kabel TRIG, ECHO, dan resistor pembagi tegangan. |
| Servo tidak bergerak | Periksa kabel sinyal di GPIO 17 serta VCC dan GND servo. |
| ESP32 restart saat servo bergerak | Gunakan catu daya 5 V terpisah untuk servo dan satukan GND-nya dengan GND ESP32. |
| Arah buka tutup terbalik | Ubah nilai `SUDUT_BUKA` dan `SUDUT_TUTUP`. |
