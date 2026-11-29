# Laporan Challenge Modul 10 — Sistem Kontrol Jarak Jauh dengan Node-RED + EMQX + Wokwi

**Nama:** …………………  **NIM:** …………………  **Level dikerjakan:** 1 / 2 / 3

## 1. Arsitektur Sistem (diagram blok)

![Arsitektur](docs/arsitektur.png)

Penjelasan singkat:
- **Uplink (monitoring):** ESP32 membaca DHT22 tiap 5 detik dan mempublikasikan suhu ke broker EMQX. Node-RED berlangganan topik itu dan menampilkannya di `ui_gauge`.
- **Downlink (kontrol):** switch / slider di dashboard mempublikasikan perintah ke broker. ESP32 berlangganan, menjalankan perintah, lalu mempublikasikan **status** kembali (feedback loop) yang ditampilkan di `ui_text`.
- **Broker:** `broker.emqx.io:1883` (publik, tanpa TLS). Semua topik berawalan `iot/[NIM]/` agar tidak bentrok dengan mahasiswa lain.

## 2. Daftar Topik MQTT

| Fungsi | Topik | Arah | Level |
|---|---|---|---|
| Suhu | `iot/[NIM]/sensor/suhu` | ESP32 → Node-RED | 1 |
| Kontrol LED (`ON`/`OFF`) | `iot/[NIM]/aktuator/led` | Node-RED → ESP32 | 1 |
| Status LED | `iot/[NIM]/status/led` | ESP32 → Node-RED | 1 |
| PWM (0–255) | `iot/[NIM]/aktuator/pwm` | Node-RED → ESP32 | 2 |
| Alarm suhu > 35 °C | `iot/[NIM]/alarm/suhu` | ESP32 → Node-RED | 2 |
| Mode (`AUTO`/`MANUAL`) | `iot/[NIM]/mode` | Node-RED → ESP32 | 3 |
| Buzzer (`ON`/`OFF`) | `iot/[NIM]/aktuator/buzzer` | Node-RED → ESP32 | 3 |
| Servo (0–180) | `iot/[NIM]/aktuator/servo` | Node-RED → ESP32 | 3 |
| Status mode | `iot/[NIM]/status/mode` | ESP32 → Node-RED | 3 |
| Status buzzer | `iot/[NIM]/status/buzzer` | ESP32 → Node-RED | 3 |
| Status servo | `iot/[NIM]/status/servo` | ESP32 → Node-RED | 3 |

## 3. Screenshot Serial Monitor Wokwi

> Tempel screenshot yang menunjukkan **publish suhu** dan **terima perintah**.

| Level 1 | Level 2 | Level 3 |
|---|---|---|
| ![](screenshots/serial_level1.png) | ![](screenshots/serial_level2.png) | ![](screenshots/serial_level3.png) |

## 4. Screenshot Dashboard Node-RED

| Level 1 | Level 2 | Level 3 |
|---|---|---|
| ![](screenshots/dashboard_level1.png) | ![](screenshots/dashboard_level2.png) | ![](screenshots/dashboard_level3.png) |

## 5. Kendala yang Dihadapi dan Solusinya

> Isi dengan kendala **yang benar-benar kamu alami**. Contoh kemungkinan (hapus yang tidak terjadi padamu):

| Kendala | Solusi |
|---|---|
| Dashboard tidak muncul di `/ui` | Memasang paket `node-red-dashboard` lewat Manage Palette |
| Data tidak masuk ke dashboard | NIM di topik sketch dan flow tidak sama; disamakan lalu Deploy ulang |
| Slider PWM mengirim terlalu banyak pesan | Opsi *send on release* (`outs: end`) pada `ui_slider` |
| Toast alarm muncul terus-menerus | Notifikasi hanya dikirim saat suhu *baru* melewati 35 °C (state disimpan di context) |
| Buzzer tidak berbunyi di Wokwi | Memakai `ledcWriteTone` (bukan `digitalWrite`) agar menghasilkan nada |
| Perintah manual tidak berefek di mode AUTO | Disengaja: ESP32 mengabaikan perintah manual saat AUTO dan menerbitkan status sebenarnya |

## 6. Link Project Wokwi

- Level 1: https://wokwi.com/projects/……………
- Level 2: https://wokwi.com/projects/……………
- Level 3: https://wokwi.com/projects/……………

## 7. File Pengumpulan

Flow: `level1/flow_level1.json`, `level2/flow_level2.json`, `level3/flow_level3.json` ·
Sketch: `levelN/sketch.ino` · Diagram: `levelN/diagram.json` · Video demo (≤ 2 menit): …………
