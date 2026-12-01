#include <ESP32Servo.h>
const int SERVO_PIN = 18;
const int ANGLE_UP = 20;      
const int ANGLE_DOWN = 120;   
const float KP = 0.02;        
const int DEADZONE = 20;      
const int DIRECTION = 1;      
Servo servo;
float angle = 70;        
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
      angle = constrain(line.toInt(), ANGLE_UP, ANGLE_DOWN);
    } else {
      int dy = line.substring(comma + 1).toInt();
      if (abs(dy) > DEADZONE) {
        angle += DIRECTION * dy * KP;
        angle = constrain(angle, ANGLE_UP, ANGLE_DOWN);
      }
    }
    servo.write((int)angle);
  }
}
