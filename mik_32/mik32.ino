#include <Arduino.h>
#include <Servo.h>
#include <Arduino_FreeRTOS.h>
#include <SoftwareSerial.h>

// ===== Пины =====
#define BUTTON_PIN 2
#define LED1 3  // индикатор активности сервопривода
#define LED2 5  // кнопка → 170°
#define LED3 6  // угол 100° (<20 см)
#define LED4 9  // угол 20° (>50 см)
#define SERVO_PIN 10

const uint8_t RX_PIN = 4;
const uint8_t TX_PIN = 7;

SoftwareSerial fpgaSerial(RX_PIN, TX_PIN);

Servo myServo;

// ===== Переменные =====
volatile uint8_t angle_from_fpga = 20;  // значение по умолчанию

// ===== Плавный поворот серво =====
void moveServoSmooth(int targetAngle, int durationMs) {
  int currentAngle = myServo.read();
  if (currentAngle == targetAngle) return;

  digitalWrite(LED1, HIGH);  // индикатор активности

  int steps = abs(targetAngle - currentAngle);
  if (steps == 0) return;

  int stepDelay = durationMs / steps;
  int step = (targetAngle > currentAngle) ? 1 : -1;

  for (int a = currentAngle; a != targetAngle; a += step) {
    myServo.write(a);
    vTaskDelay(pdMS_TO_TICKS(stepDelay));
  }

  digitalWrite(LED1, LOW);
}

// ===== Задачи FreeRTOS =====

void Task_ReadAngle(void *pvParameters) {
  for (;;) {
    if (fpgaSerial.available()) {
      uint8_t b = fpgaSerial.read();

      if (b == 20 || b == 100) {
        angle_from_fpga = b;
      }
    }
    vTaskDelay(pdMS_TO_TICKS(5));
  }
}


// 2. Управление сервоприводом + LED‑индикация
void Task_ServoControl(void *pvParameters) {
  for (;;) {
    bool buttonPressed = (digitalRead(BUTTON_PIN) == LOW);

    if (buttonPressed) {
      // кнопка → 170°
      digitalWrite(LED2, HIGH);
      digitalWrite(LED3, LOW);
      digitalWrite(LED4, LOW);

      moveServoSmooth(170, 500);

      digitalWrite(LED2, LOW);
    } else {
      // угол от ПЛИС
      if (angle_from_fpga == 100) {
        digitalWrite(LED3, HIGH);
        digitalWrite(LED4, LOW);
        digitalWrite(LED2, LOW);

        moveServoSmooth(100, 2000);
      }
      else if (angle_from_fpga == 20) {
        digitalWrite(LED4, HIGH);
        digitalWrite(LED3, LOW);
        digitalWrite(LED2, LOW);

        moveServoSmooth(20, 1000);
      }
    }

    vTaskDelay(pdMS_TO_TICKS(20));
  }
}

// ===== Setup =====
void setup() {
  fpgaSerial.begin(9600);  // UART на пинах 0 (RX) и 1 (TX)

  pinMode(BUTTON_PIN, INPUT_PULLUP);

  pinMode(LED1, OUTPUT);
  pinMode(LED2, OUTPUT);
  pinMode(LED3, OUTPUT);
  pinMode(LED4, OUTPUT);

  myServo.attach(SERVO_PIN);
  myServo.write(0);

  xTaskCreate(Task_ReadAngle, "ReadAngle", 128, NULL, 2, NULL);
  xTaskCreate(Task_ServoControl, "ServoCtrl", 128, NULL, 2, NULL);

  vTaskStartScheduler();
}

void loop() {
  // пусто
}
