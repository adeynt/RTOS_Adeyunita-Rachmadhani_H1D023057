# Arduino RTOS 2 Task - Pemrograman Sistem Tertanam
Proyek ini mendemonstrasikan implementasi sistem operasi real-time (**FreeRTOS**) pada Arduino Uno. Sistem ini menggunakan dua *task* yang berjalan secara independen untuk menangani input tombol dan output LED secara sinkron.

## Identitas
- Nama: Adeyunita Rachmadhani
- NIM: H1D023057
- Pemrograman Sistem Tertanam A

## Rangkaian (Hardware)
- Arduino Uno
- Push Button terhubung ke Pin 2
- LED terhubung ke Pin 13
- Resistor sebagai pembatas arus LED.

## Wiring Diagram
![Wiring DIgram RTOS](WiringDiagramRTOS.jpeg)

## Penjelasan Kode

Berikut adalah penjelasan kode dari sistem RTOS 2 task:

| Baris Kode | Penjelasan |
| :--- | :--- |
| `#include <Arduino_FreeRTOS.h>` | Mengimpor library FreeRTOS agar Arduino dapat menjalankan sistem multitasking. |
| `bool statusTombol = false;` | Variabel global sebagai bendera (flag) untuk komunikasi/sinkronisasi antar-task. |
| `void setup() { ... }` | Fungsi inisialisasi yang hanya berjalan satu kali saat perangkat aktif. |
| `pinMode(2, INPUT_PULLUP);` | Mengatur Pin 2 sebagai input dengan resistor pull-up internal (aktif saat LOW). |
| `pinMode(13, OUTPUT);` | Mengatur Pin 13 sebagai output untuk mengendalikan LED. |
| `xTaskCreate(TaskBacaSensor, ...)` | Membuat tugas pertama untuk membaca input tombol dengan prioritas 1. |
| `xTaskCreate(TaskKontrolLED, ...)` | Membuat tugas kedua untuk mengontrol output LED dengan prioritas 1. |
| `void loop() { }` | Dibiarkan kosong karena alur kerja sudah dikelola oleh scheduler FreeRTOS. |
| `void TaskBacaSensor(...)` | Definisi fungsi untuk Task 1 (Pemantau Input). |
| `for (;;) { ... }` | Infinite loop yang memastikan task berjalan terus-menerus selama sistem aktif. |
| `if (digitalRead(2) == LOW)` | Mengecek apakah tombol ditekan (logika LOW karena menggunakan pull-up). |
| `statusTombol = true;` | Memberikan sinyal ke task lain bahwa tombol telah dideteksi. |
| `vTaskDelay(pdMS_TO_TICKS(10));` | Mengistirahatkan task selama 10ms agar CPU bisa menjalankan task lainnya. |
| `void TaskKontrolLED(...)` | Definisi fungsi untuk Task 2 (Pengatur Output). |
| `if (statusTombol == true)` | Memeriksa apakah ada sinyal (perintah) yang dikirim oleh Task 1. |
| `digitalWrite(13, HIGH);` | Memberikan tegangan pada Pin 13 untuk menyalakan LED. |
| `vTaskDelay(pdMS_TO_TICKS(500));` | Menahan kondisi LED tetap menyala selama 0.5 detik secara non-blocking. |
| `digitalWrite(13, LOW);` | Memutus tegangan pada Pin 13 untuk mematikan LED. |
| `statusTombol = false;` | Mereset sinyal agar LED tidak menyala berulang tanpa penekanan tombol baru. |
| `vTaskDelay(pdMS_TO_TICKS(10));` | Jeda rutin 10ms untuk pengecekan status secara berkala. |


## Tautan
1. Wokwi: https://wokwi.com/projects/463052795350503425