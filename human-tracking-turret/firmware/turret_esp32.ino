#include <ESP32Servo.h>

// ---- Ayarlar ----
const int SERVO_PIN = 18;
const int ANGLE_UP = 20;      // küçük açı = yukarı
const int ANGLE_DOWN = 120;   // büyük açı = aşağı
const float KP = 0.02;        // piksel başına derece (büyütürsen daha hızlı döner)
const int DEADZONE = 20;      // bu kadar pikselden küçük sapmada hareket etme
const int DIRECTION = 1;      // servo ters yöne gidiyorsa -1 yap

Servo servo;
float angle = 70;             // başlangıç açısı (orta)

void setup() {
  Serial.begin(115200);
  Serial.setTimeout(20);
  servo.setPeriodHertz(50);
  servo.attach(SERVO_PIN, 500, 2400);
  servo.write((int)angle);
}

void loop() {
  if (Serial.available()) {
    String line = Serial.readStringUntil('\n');
    line.trim();
    if (line.length() == 0) return;

    int comma = line.indexOf(',');
    if (comma < 0) {
      // Tek sayı geldiyse test için doğrudan açı olarak kullan (ör. 90)
      angle = constrain(line.toInt(), ANGLE_UP, ANGLE_DOWN);
    } else {
      // "dx,dy" geldiyse sadece dy kullanılıyor (y ekseni)
      int dy = line.substring(comma + 1).toInt();
      if (abs(dy) > DEADZONE) {
        angle += DIRECTION * dy * KP;
        angle = constrain(angle, ANGLE_UP, ANGLE_DOWN);
      }
    }
    servo.write((int)angle);
  }
}
