#include "BluetoothSerial.h"
BluetoothSerial SerialBT;

// ====================== Motor Pins ========================
const int ENA = 23;  // PWM kiri
const int IN1 = 22;
const int IN2 = 21;
const int ENB = 19;  // PWM kanan
const int IN3 = 18;
const int IN4 = 5;

void setup() {
  Serial.begin(115200);
  SerialBT.begin("ESP32_CAR");
  Serial.println("✅ Bluetooth aktif! Pair dengan: ESP32_CAR");

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopAll();
}

// ================== Fungsi Motor ==================
void kiriMaju()   { digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW); }
void kiriMundur() { digitalWrite(IN1, LOW);  digitalWrite(IN2, HIGH); }
void kananMaju()  { digitalWrite(IN3, LOW);  digitalWrite(IN4, HIGH); }
void kananMundur(){ digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW); }

void stopAll() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

// ================== Loop ==================
void loop() {
  if (SerialBT.available()) {
    char cmd = SerialBT.read();
    Serial.print("CMD: ");
    Serial.println(cmd);

    if (cmd == 'F') { // ⬆️ SEKARANG = MUNDUR
      kiriMundur(); kananMundur();
      analogWrite(ENA, 180);
      analogWrite(ENB, 180);
    }
    else if (cmd == 'B') { // ⬇️ SEKARANG = MAJU
      kiriMaju(); kananMaju();
      analogWrite(ENA, 180);
      analogWrite(ENB, 180);
    }
    else if (cmd == 'L') { // ⬅️ = KIRI
      kiriMaju(); kananMundur();
      analogWrite(ENA, 180);
      analogWrite(ENB, 180);
    }
    else if (cmd == 'R') { // ➡️ = KANAN
      kiriMundur(); kananMaju();
      analogWrite(ENA, 180);
      analogWrite(ENB, 180);
    }
    else if (cmd == 'S') {
      stopAll();
    }
  }
}
