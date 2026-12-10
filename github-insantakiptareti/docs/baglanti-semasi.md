# Bağlantı Şeması

## Genel Bakış

```
                 USB (115200 baud, "dx,dy\n")
 Bilgisayar ───────────────────────────────► ESP32
                                              │
                         GPIO 26 (STEP) ──────┤
                         GPIO 27 (DIR)  ──────┼──► TMC2208 ──► NEMA 17 (X ekseni)
                         GPIO 25 (EN)   ──────┤        ▲
                                              │        │ 12V adaptör
                         GPIO 18 (PWM)  ──────┴──► MG996R servo (Y ekseni)
```

## MG996R Servo (Y ekseni)

| Servo kablosu    | Bağlandığı yer          |
| ---------------- | ----------------------- |
| Turuncu (sinyal) | ESP32 GPIO 18           |
| Kırmızı (+)      | 5V (şimdilik ESP32'den) |
| Kahverengi (GND) | Ortak GND               |

Servo hareket aralığı yazılımla sınırlandırılmıştır: **20°** (en yukarı) – **120°** (en aşağı), başlangıç konumu **70°**.

## TMC2208 Sürücü + NEMA 17 (X ekseni)

| TMC2208 pini   | Bağlandığı yer                    |
| -------------- | --------------------------------- |
| STEP           | ESP32 GPIO 26                     |
| DIR            | ESP32 GPIO 27                     |
| EN             | ESP32 GPIO 25 (LOW = motor aktif) |
| VM             | 12V adaptör (+)                   |
| GND (güç)      | 12V adaptör (−)                   |
| VIO            | ESP32 3.3V                        |
| GND (mantık)   | Ortak GND                         |
| A1, A2, B1, B2 | NEMA 17'nin 4 kablosu             |

VM ile GND arasına kondansatör bağlıdır.

Kodda motorun bir turu **3200 adım** (1/16 mikroadım) olarak hesaplanmıştır.

## Haberleşme

| Özellik      | Değer                                                  |
| ------------ | ------------------------------------------------------ |
| Bağlantı     | USB (seri port)                                        |
| Hız          | 115200 baud                                            |
| Veri formatı | `dx,dy` + satır sonu (`\n`)                            |
| Örnek        | `-42,15` → hedef merkezin 42 px solunda, 15 px altında |
| Ölü bölge    | ±15 px (bu sapmanın altında motorlar hareket etmez)    |

## Önemli

**Tüm GND'ler birbirine bağlı olmalı** (ESP32, adaptör, sürücü, servo). Servo, ortak GND yapılana kadar düzgün çalışmadı.

<!-- Şema görseli: ![Bağlantı şeması](../fotograflar/asamalar/baglanti.jpg) -->
