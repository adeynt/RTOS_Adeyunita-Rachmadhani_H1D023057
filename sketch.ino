#include <Arduino_FreeRTOS.h>

// variabel penghubung antar task
bool statusTombol = false; 

void setup() {
  pinMode(2, INPUT_PULLUP); // tombol
  pinMode(13, OUTPUT);      // LED
  
  // Task
  xTaskCreate(TaskBacaSensor, "TaskSensor", 100, NULL, 1, NULL);
  xTaskCreate(TaskKontrolLED, "TaskLED", 100, NULL, 1, NULL);
}

void loop() {
}

// --- TASK 1 MEMANTAU INPUT ---
void TaskBacaSensor(void *pvParameters) {
  for (;;) {
    // tombol ditekan (LOW)
    if (digitalRead(2) == LOW) { 
      statusTombol = true; // set variabel jadi true
    }
    vTaskDelay(pdMS_TO_TICKS(10)); // rest 10ms
  }
}

// --- TASK 2 MENGATUR OUTPUT ---
void TaskKontrolLED(void *pvParameters) {
  for (;;) {
    // cek apakah ada kiriman data dari Task 1
    if (statusTombol == true) {
      digitalWrite(13, HIGH);
      vTaskDelay(pdMS_TO_TICKS(500)); // LED nyala 0.5 detik
      digitalWrite(13, LOW);
      
      statusTombol = false; // kembalikan ke false agar tidak nyala terus
    }
    vTaskDelay(pdMS_TO_TICKS(10)); // Cek lagi tiap 10ms
  }
}