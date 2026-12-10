# İnsan Takip Tareti

Kameradan gelen görüntüde insanı tespit edip ona kilitlenen, iki eksende dönebilen bir taret sistemi.

Görüntü işleme bilgisayarda yapılır. Bilgisayar, hedefin ekran merkezinden ne kadar uzakta olduğunu hesaplar ve bu bilgiyi USB (seri port) üzerinden ESP32'ye gönderir. ESP32 de motorları çevirerek hedefi ekranın ortasına getirmeye çalışır.

![Taret](fotograflar/sonuc/taret.jpg)
<!-- Fotoğrafı fotograflar/sonuc/ klasörüne "taret.jpg" adıyla koyunca burada görünecek -->

---

## Nasıl Çalışır?

```
 Webcam ──► Bilgisayar (Python)            ──► ESP32                ──► Motorlar
           YOLOv8n ile insan tespiti           "dx,dy" verisini okur     NEMA 17 → sağa/sola (X)
           En büyük kutu = en yakın kişi        motor komutlarına çevirir MG996R  → yukarı/aşağı (Y)
           Hedef: kutunun üst %10'u (kafa)
           Merkezden sapma (dx, dy) hesaplanır
```

1. Webcam görüntüsü bilgisayarda OpenCV ile alınır.
2. YOLOv8-nano modeli sadece "insan" sınıfını arar.
3. Birden fazla kişi varsa en büyük kutu (kameraya en yakın kişi) seçilir.
4. Hedef noktası, kutunun üstten %10'luk kısmıdır (kafa bölgesi).
5. Bu noktanın görüntü merkezine göre yatay (dx) ve dikey (dy) sapması hesaplanır.
6. Sapma, seri port üzerinden `"dx,dy"` formatında saniyede birkaç kez ESP32'ye gönderilir.
7. ESP32, dx'e göre step motoru, dy'ye göre servoyu hareket ettirir.

---

## Kullanılan Malzemeler

### Elektronik

| Malzeme | Görevi | Not |
|---|---|---|
| ESP32-S (30 pin, Micro USB) | Motorları kontrol eden kart | Bilgisayara USB ile bağlı |
| NEMA 17 step motor (34 mm gövde) | X ekseni, sağa/sola dönüş | Anma akımı 0.8 A |
| TMC2208 step motor sürücü | NEMA 17'yi sürer | Sessiz ve az ısınarak çalışıyor |
| MG996R servo (180°) | Y ekseni, yukarı/aşağı | Açı aralığı 20° (yukarı) – 120° (aşağı) |
| Logitech C260 webcam | Görüntü alma | Bilgisayara USB ile bağlı |
| 12V adaptör | Step motor ve sürücü beslemesi | |
| LM2596 voltaj düşürücü (5V) | Servo beslemesi için | Şu an devre dışı, bkz. [sorunlar](docs/sorunlar-ve-cozumler.md) |
| Kondansatör | Sürücü giriş gerilimini dengeler | |
| Breadboard, jumper kablolar | Bağlantılar | |

### Mekanik

Tüm gövde parçaları 3D yazıcıyla basıldı. STL dosyaları [`3d-model/`](3d-model/) klasöründe.

### Yazılım

| Taraf | Kullanılanlar |
|---|---|
| Bilgisayar | Python 3.12, OpenCV, Ultralytics (YOLOv8n), PySerial |
| ESP32 | Arduino IDE, AccelStepper, ESP32Servo |

---

## Klasör Yapısı

```
taret/
├── pc/               → Bilgisayarda çalışan Python kodları (görüntü işleme)
├── esp32/            → ESP32'ye yüklenen Arduino kodu (motor kontrolü)
├── 3d-model/         → 3D baskı parçalarının STL dosyaları
├── docs/             → Bağlantı şeması, sorunlar ve çözümler
└── fotograflar/      → Proje fotoğrafları ve ekran görüntüleri
```

---

## Kurulum ve Çalıştırma

### 1. ESP32 tarafı
1. Arduino IDE'ye ESP32 kart desteğini ekle.
2. **Kütüphane Yöneticisi**'nden `AccelStepper` ve `ESP32Servo` kütüphanelerini kur.
3. `esp32/taret_esp32/taret_esp32.ino` dosyasını aç ve ESP32'ye yükle.

### 2. Bilgisayar tarafı
```bash
cd pc
pip install -r requirements.txt
python main.py
```
> Kodun içindeki seri port adını (ör. `COM3`) ve kamera numarasını kendi bilgisayarına göre değiştir.
> YOLO model dosyası (`yolov8n.pt`) ilk çalıştırmada otomatik indirilir.

---

## Proje Ekibi

| İsim | Sorumlu Olduğu Kısım |
|---|---|
| | Taret nedir, benzer çalışmalar, farkımız |
| | Donanım parçaları |
| | Donanım–yazılım senkronizasyonu |
| | Yazılım |

---

## Durum

- [x] Mekanik tasarım ve 3D baskı
- [x] YOLOv8n ile insan tespiti
- [x] Hedef seçme ve sapma (dx, dy) hesabı
- [x] Y ekseni (servo) kontrolü
- [x] X ekseni (step motor) kontrolü
- [x] PC → ESP32 seri haberleşme
- [ ] Servo için harici 5V besleme
- [ ] Tüm elektroniğin kutuya yerleştirilmesi
