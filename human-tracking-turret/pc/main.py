import time

import cv2
import serial
from ultralytics import YOLO

# ---- Ayarlar ----
PORT = "COM3"          # ESP32'nin bağlı olduğu port (Aygıt Yöneticisi'nden bak)
BAUD = 115200
CAMERA_INDEX = 0       # Webcam gelince gerekirse 1 yap
HEAD_RATIO = 0.10      # Hedef noktası: kutunun üstünden %10 aşağısı (kafa bölgesi)
SEND_EVERY = 3         # Kaç karede bir veri gönderilsin

model = YOLO("yolov8n.pt")
ser = serial.Serial(PORT, BAUD, timeout=0.01)
time.sleep(2)  # ESP32 seri port açılınca resetlenir, açılmasını bekle

cap = cv2.VideoCapture(CAMERA_INDEX)
frame_count = 0

while True:
    ok, frame = cap.read()
    if not ok:
        break

    h, w = frame.shape[:2]
    results = model(frame, classes=[0], verbose=False)  # sadece insan
    boxes = results[0].boxes

    if len(boxes) > 0:
        xyxy = boxes.xyxy.cpu().numpy()
        areas = (xyxy[:, 2] - xyxy[:, 0]) * (xyxy[:, 3] - xyxy[:, 1])
        x1, y1, x2, y2 = xyxy[areas.argmax()]  # en büyük kutu = en yakın kişi

        target_x = (x1 + x2) / 2
        target_y = y1 + (y2 - y1) * HEAD_RATIO
        dx = int(target_x - w / 2)
        dy = int(target_y - h / 2)

        if frame_count % SEND_EVERY == 0:
            ser.write(f"{dx},{dy}\n".encode())

        cv2.rectangle(frame, (int(x1), int(y1)), (int(x2), int(y2)), (0, 255, 0), 2)
        cv2.circle(frame, (int(target_x), int(target_y)), 6, (0, 0, 255), -1)

    cv2.circle(frame, (w // 2, h // 2), 6, (255, 0, 0), -1)  # görüntü merkezi
    cv2.imshow("Turret", frame)
    frame_count += 1

    if cv2.waitKey(1) & 0xFF == ord("q"):
        break

cap.release()
ser.close()
cv2.destroyAllWindows()
