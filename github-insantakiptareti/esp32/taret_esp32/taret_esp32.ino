#include <AccelStepper.h>
#include <ESP32Servo.h>

// ===== PINLER =====
#define STEP_PIN  26
#define DIR_PIN   27
#define EN_PIN    25
#define SERVO_PIN 18

// ===== MEKANIK =====
const float ADIM_TUR    = 3200.0;   // 1/16 mikroadim: motor mili 1 tur
const float DISLI_ORANI = 1.0;      // tabla dis sayisi / kucuk disli dis sayisi  (SONRA DEGISTIR)
const float ADIM_DERECE = ADIM_TUR * DISLI_ORANI / 360.0;

// ===== KAMERA =====
const float YATAY_FOV   = 60.0;
const float DIKEY_FOV   = 45.0;
const float GORUNTU_GEN = 640.0;
const float GORUNTU_YUK = 480.0;

// ===== KONTROL AYARLARI =====
const float KAZANC_X  = 1.5;        // disli orani girilince 0.7'ye indir
const float KAZANC_Y  = 0.6;
const int   OLU_BOLGE = 15;
const int   X_YON = 1;              // ters donerse -1 yap
const int   Y_YON = 1;              // ters donerse -1 yap

// ===== MOTOR HIZI =====
const float MAX_HIZ = 10000;        // adim/sn  (tik sesi/titreme olursa 7000'e indir)
const float IVME    = 40000;        // adim/sn^2

// ===== SERVO =====
const float ANGLE_UP    = 20;
const float ANGLE_DOWN  = 120;
const float ANGLE_START = 70;

AccelStepper stepper(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);
Servo servo;
float servoAci = ANGLE_START;

char tampon[32];
int idx = 0;

void komutIsle(char* s) {
  int dx, dy;
  if (sscanf(s, "%d,%d", &dx, &dy) != 2) return;

  // ---- X ekseni (NEMA 17) - sinirsiz ----
  if (abs(dx) > OLU_BOLGE) {
    float derece = dx * (YATAY_FOV / GORUNTU_GEN) * KAZANC_X;
    long hedef = stepper.currentPosition() + X_YON * lroundf(derece * ADIM_DERECE);
    stepper.moveTo(hedef);
  }

  // ---- Y ekseni (MG996R) ----
  if (abs(dy) > OLU_BOLGE) {
    servoAci += Y_YON * dy * (DIKEY_FOV / GORUNTU_YUK) * KAZANC_Y;
    servoAci = constrain(servoAci, ANGLE_UP, ANGLE_DOWN);
    servo.write((int)lroundf(servoAci));
  }
}

void seriOku() {
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      tampon[idx] = '\0';
      komutIsle(tampon);
      idx = 0;
    } else if (c != '\r' && idx < 31) {
      tampon[idx++] = c;
    }
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(EN_PIN, OUTPUT);
  digitalWrite(EN_PIN, LOW);

  stepper.setMaxSpeed(MAX_HIZ);
  stepper.setAcceleration(IVME);
  stepper.setCurrentPosition(0);

  servo.attach(SERVO_PIN);
  servo.write((int)ANGLE_START);

  Serial.println("Taret hazir. Format: dx,dy");
}

void loop() {
  seriOku();
  stepper.run();
}