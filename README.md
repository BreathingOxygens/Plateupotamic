# Modul 10 — Challenge: Sistem Kontrol Jarak Jauh (Node-RED + EMQX + Wokwi)

Nama   : Akbar Faiz Abdillah

NPM    : 2410010159

Dashboard Node-RED mengontrol dan memantau ESP32 simulasi (Wokwi) lewat broker publik `broker.emqx.io:1883`.
Komunikasi dua arah: **uplink** (suhu, status) dan **downlink** (perintah LED / PWM / buzzer / servo).

```
level1/  flow_level1.json  sketch.ino  diagram.json  libraries.txt
level2/  flow_level2.json  sketch.ino  diagram.json  libraries.txt
level3/  flow_level3.json  sketch.ino  diagram.json  libraries.txt
docs/    arsitektur.png    (diagram blok)
LAPORAN.md
```

## Langkah 0 — Ganti NIM (wajib, sekali saja)

Semua topik berawalan `iot/NIMKAMU/...`. Ganti `NIMKAMU` dengan NIM kamu di **semua file** sekaligus.

Di VS Code: buka folder `modul10` → `Ctrl+Shift+H` → cari `NIMKAMU`, ganti dengan NIM-mu → **Replace All**.

Setelah itu, di tiap `sketch.ino` baris `#define NIM "..."` otomatis sudah berisi NIM-mu.

## Langkah 1 — Siapkan Node-RED

1. Node-RED → menu ☰ → **Manage palette** → tab **Install** → cari `node-red-dashboard` → Install.
   (Kalau sudah ada di tab *Nodes*, lewati.)
2. Menu ☰ → **Import** → pilih `level1/flow_level1.json` → Import → **Deploy**.
3. Dashboard: `http://localhost:1880/ui`
4. Node MQTT di pojok node harus berstatus **connected** (hijau). Broker-nya `broker.emqx.io:1883`, tanpa TLS, tanpa login.

## Langkah 2 — Siapkan Wokwi

1. Buka <https://wokwi.com> → **New Project** → **ESP32**.
2. Ganti isi `sketch.ino` dengan file di folder level yang dikerjakan.
3. Tab `diagram.json` → paste isi `diagram.json` level itu.
4. Tab `libraries.txt` (kalau belum ada: tombol ▼ di sebelah tab → *New file*) → paste isi `libraries.txt`.
   Atau lewat **Library Manager** (ikon `+`): PubSubClient, DHT sensor library, Adafruit Unified Sensor, dan ESP32Servo (Level 3).
5. Klik ▶ Start. Serial Monitor harus menampilkan `terhubung`, `MQTT ... OK`, lalu `[PUB] iot/<NIM>/sensor/suhu -> 24.0` tiap 5 detik.
6. Simpan project (**Save**), lalu salin link-nya untuk laporan (satu project per level).

Peta pin: DHT22 → GPIO 15, LED → GPIO 2 (lewat resistor 220 Ω), Buzzer → GPIO 4, Servo → GPIO 13.

## Langkah 3 — Uji tiap level

Tip: pakai **MQTT Explorer** (host `broker.emqx.io`, port 1883) atau `mosquitto_sub -h broker.emqx.io -t "iot/<NIM>/#" -v` untuk melihat semua topik.

**Level 1**
- Klik sensor DHT22 di Wokwi, geser slider suhu → angka di gauge dashboard berubah (≤ 5 detik).
- Nyalakan switch LED di dashboard → LED Wokwi menyala, teks *Status LED* menjadi `ON` (feedback dari ESP32). Matikan → `OFF`.

**Level 2** (tambahan)
- Geser slider PWM → kecerahan LED berubah.
- Set suhu DHT22 ke 36 °C → toast merah muncul di dashboard, teks *Kondisi Suhu* merah, dan *Alarm dari ESP32* menampilkan `ALARM: ...`.
- Turunkan ke ≤ 35 °C → kembali `Normal`.

**Level 3** (tambahan)
- Mode **MANUAL** (default): switch Buzzer dan slider Servo bekerja penuh.
- Nyalakan switch **Mode** → AUTO. Suhu > 35 → buzzer menyala + servo 90°; suhu ≤ 35 → buzzer mati + servo 0°.
- Di mode AUTO, perintah manual diabaikan oleh ESP32 (kelihatan di Serial Monitor), status aktuator di dashboard tetap menunjukkan kondisi sebenarnya.

> Catatan: ESP32 membaca suhu tiap 5 detik, jadi respons mode AUTO / alarm muncul paling lambat 5 detik setelah suhu diubah.

## Langkah 4 — Bukti untuk dikumpulkan

- Screenshot Serial Monitor Wokwi (ada publish suhu + terima perintah).
- Screenshot dashboard Node-RED tiap level.
- Video demo ≤ 2 menit: (a) suhu berubah di dashboard, (b) switch ON → LED menyala, (c) switch OFF → LED padam. Level 2/3: tambahkan toast alarm dan mode AUTO.
- Isi `LAPORAN.md` (link Wokwi tiap level, screenshot, kendala).

## Troubleshooting singkat

| Gejala | Penyebab umum | Solusi |
|---|---|---|
| Dashboard kosong / tidak ada `/ui` | `node-red-dashboard` belum terpasang | Manage palette → Install |
| Gauge tidak bergerak | Topik beda NIM antara sketch dan flow | Cek ulang Langkah 0, Deploy ulang |
| Wokwi `gagal rc=-2` | Broker tidak terjangkau | Pastikan `broker.emqx.io`, port 1883 |
| LED tidak merespons | Topik / NIM tidak sama persis | Bandingkan di MQTT Explorer |
| Compile error `ledcAttach` / `ledcSetup` | Beda versi core Arduino-ESP32 | Sketch sudah menangani v2 & v3; pastikan salin utuh |
