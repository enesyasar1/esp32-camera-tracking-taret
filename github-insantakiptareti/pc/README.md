# Bilgisayar Kodu (Python)

Masaüstündeki `taret_pc` klasöründeki `.py` dosyalarını buraya kopyala.

Ana dosyanın adı `main.py` değilse, ana README'deki çalıştırma komutunu da ona göre düzelt.

## Ne yapar?
- Webcam görüntüsünü alır (OpenCV)
- YOLOv8n ile insanları bulur (`classes=[0]`)
- En büyük kutuyu hedef seçer, kafa bölgesini (üstten %10) nişan alır
- Merkezden sapmayı (`dx`, `dy`) hesaplar
- Seri porttan ESP32'ye `"dx,dy\n"` olarak gönderir

## Ayarlanması gerekenler
| Ayar | Açıklama |
|---|---|
| Seri port | Windows'ta `COM3`, `COM4` gibi. Aygıt Yöneticisi'nden bakılır |
| Kamera numarası | Dahili kamera `0`, Logitech webcam `1` |
| `HEAD_RATIO` | Kutunun üstünden yüzde kaçının hedef alınacağı (şu an 0.10) |
