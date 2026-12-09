#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>
#include "esp_sleep.h"

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

Servo gasValveServo;

#define uS_TO_S_FACTOR 1000000ULL
const uint64_t SLEEP_DURATION_SEC = 30;
const unsigned long ACTIVE_DURATION_MS = 5UL * 60UL * 1000UL;

const int mq2Pin = 34;     // Analog input MQ-2
const int buzzerPin = 25;  // Passive buzzer
const int ledPin = 4;      // LED amaran
const int servoPin = 18;   // Signal PWM servo motor

const int VALVE_OPEN_ANGLE = 0;     // Sudut injap terbuka (prototaip)
const int VALVE_CLOSED_ANGLE = 90;  // Sudut injap tertutup apabila trigger

int gasThreshold = 1800;
unsigned long awakeStartTime = 0;
bool valveClosed = false;

void goToDeepSleep() {
  noTone(buzzerPin);
  digitalWrite(ledPin, LOW);
  gasValveServo.detach();  // Kurangkan gegaran/arus servo semasa tidur

  display.ssd1306_command(SSD1306_DISPLAYOFF);
  Serial.println("Masuk ke Deep Sleep 30 saat...");
  Serial.flush();

  esp_sleep_enable_timer_wakeup(SLEEP_DURATION_SEC * uS_TO_S_FACTOR);
  esp_deep_sleep_start();
}

void setup() {
  Serial.begin(115200);

  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  noTone(buzzerPin);

  // Alamatkan PWM servo pada ESP32
  ESP32PWM::allocateTimer(0);
  gasValveServo.setPeriodHertz(50);
  gasValveServo.attach(servoPin, 500, 2500);
  gasValveServo.write(VALVE_OPEN_ANGLE);
  valveClosed = false;

  Wire.begin(21, 22);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED tidak dikesan. Semak alamat 0x3C / 0x3D atau wayar I2C.");
    for (;;)
      ;
  }
  display.ssd1306_command(SSD1306_DISPLAYON);

  for (int i = 10; i > 0; i--) {
    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(14, 8);
    display.println("SISTEM GAS MQ-2");
    display.setCursor(10, 26);
    display.println("Pemanasan sensor...");
    display.setTextSize(2);
    display.setCursor(46, 44);
    display.print(i);
    display.print("s");
    display.display();
    delay(1000);
  }

  awakeStartTime = millis();
  Serial.println("Sistem aktif selama 5 minit...");
}

void loop() {
  unsigned long elapsedMs = millis() - awakeStartTime;
  if (elapsedMs >= ACTIVE_DURATION_MS) {
    goToDeepSleep();
  }

  unsigned long remainingSec = (ACTIVE_DURATION_MS - elapsedMs) / 1000UL;
  int gasValue = analogRead(mq2Pin);
  int barWidth = map(gasValue, 0, 4095, 0, 120);
  if (barWidth < 0) barWidth = 0;
  if (barWidth > 120) barWidth = 120;

  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("GAS MONITOR ");
  display.print(remainingSec);
  display.print("s");
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 18);
  display.print("Bacaan:");
  display.setTextSize(2);
  display.setCursor(48, 14);
  display.print(gasValue);

  display.drawRect(0, 34, 124, 10, SSD1306_WHITE);
  display.fillRect(2, 36, barWidth, 6, SSD1306_WHITE);

  if (gasValue > gasThreshold) {
    if (!valveClosed) {
      gasValveServo.write(VALVE_CLOSED_ANGLE);
      valveClosed = true;
      Serial.println("TRIGGER! Injap ditutup oleh servo.");
    }

    display.fillRect(0, 48, 128, 16, SSD1306_WHITE);
    display.setTextColor(SSD1306_BLACK);
    display.setTextSize(1);
    display.setCursor(8, 52);
    display.println("AMARAN! INJAP TUTUP!");
    display.display();

    digitalWrite(ledPin, HIGH);
    tone(buzzerPin, 2500);
    delay(150);
    tone(buzzerPin, 1500);
    delay(150);
    noTone(buzzerPin);
  } else {
    if (valveClosed) {
      gasValveServo.write(VALVE_OPEN_ANGLE);
      valveClosed = false;
      Serial.println("SELAMAT! Injap dibuka semula.");
    }

    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(1);
    display.setCursor(22, 52);
    display.println("STATUS: SELAMAT");
    display.display();

    digitalWrite(ledPin, LOW);
    noTone(buzzerPin);
    delay(400);
  }
}