# ESP32 Kodu (Arduino)

ESP32'ye yüklediğin Arduino kodunu bu klasöre **`taret_esp32.ino`** adıyla kaydet.

> Arduino IDE, `.ino` dosyasının adının bulunduğu klasörün adıyla aynı olmasını ister. Bu yüzden adı `taret_esp32.ino` olmalı.

## Gerekli kütüphaneler
- AccelStepper
- ESP32Servo

## Ne yapar?
- Seri porttan `"dx,dy"` satırlarını okur
- `dx` → NEMA 17 step motoru (TMC2208 üzerinden) sağa/sola çevirir
- `dy` → MG996R servoyu 20°–120° arasında yukarı/aşağı hareket ettirir

Pin bağlantıları için: [docs/baglanti-semasi.md](../../docs/baglanti-semasi.md)
