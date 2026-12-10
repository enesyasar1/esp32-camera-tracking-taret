import time
import cv2
import serial
from ultralytics import YOLO

# ===== AYARLAR =====
PORT = "COM6"            # Arduino IDE > Araclar > Port menusundeki numara
BAUD = 115200
KAMERA = 1               # webcam
HEAD_RATIO = 0.10        # kutunun ustunden %10 = kafa bolgesi
GONDERIM_ARALIGI = 2     # kac karede bir gonderilsin
PENCERE = "Taret Takip"

# ===== BASLATMA =====
model = YOLO("yolov8n.pt")

cap = cv2.VideoCapture(KAMERA, cv2.CAP_DSHOW)
cap.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
cap.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)

ser = serial.Serial(PORT, BAUD, timeout=0)
time.sleep(2)            # port acilinca ESP32 resetlenir, hazir olmasini bekle
print("Seri port acildi:", PORT)

# Tam ekran pencere
cv2.namedWindow(PENCERE, cv2.WINDOW_NORMAL)
cv2.setWindowProperty(PENCERE, cv2.WND_PROP_FULLSCREEN, cv2.WINDOW_FULLSCREEN)

sayac = 0

while True:
    ok, frame = cap.read()
    if not ok:
        print("Kamera goruntusu alinamadi")
        break

    h, w = frame.shape[:2]
    cx, cy = w // 2, h // 2

    # Sadece insan (class 0)
    sonuc = model(frame, classes=[0], verbose=False)[0]

    # En buyuk kutu = en yakin kisi
    hedef = None
    en_buyuk = 0
    for kutu in sonuc.boxes.xyxy.cpu().numpy():
        x1, y1, x2, y2 = kutu
        alan = (x2 - x1) * (y2 - y1)
        if alan > en_buyuk:
            en_buyuk = alan
            hedef = (x1, y1, x2, y2)

    sayac += 1

    if hedef is not None:
        x1, y1, x2, y2 = map(int, hedef)
        tx = (x1 + x2) // 2
        ty = int(y1 + (y2 - y1) * HEAD_RATIO)

        dx = tx - cx     # + ise hedef sagda
        dy = ty - cy     # + ise hedef asagida

        # Cizimler
        cv2.rectangle(frame, (x1, y1), (x2, y2), (0, 255, 0), 2)
        cv2.circle(frame, (tx, ty), 6, (0, 0, 255), -1)
        cv2.line(frame, (cx, cy), (tx, ty), (255, 0, 0), 1)
        cv2.putText(frame, f"dx={dx} dy={dy}", (10, 30),
                    cv2.FONT_HERSHEY_SIMPLEX, 0.8, (0, 255, 255), 2)

        # ESP32'ye gonder
        if sayac % GONDERIM_ARALIGI == 0:
            ser.write(f"{dx},{dy}\n".encode())

    # Ekran merkezi (arti isareti)
    cv2.drawMarker(frame, (cx, cy), (255, 255, 255), cv2.MARKER_CROSS, 20, 2)

    cv2.imshow(PENCERE, frame)
    if cv2.waitKey(1) & 0xFF == ord('q'):
        break

cap.release()
cv2.destroyAllWindows()
ser.close()