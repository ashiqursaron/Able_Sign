from flask import Flask, request, jsonify
from flask_cors import CORS
import base64, cv2, numpy as np
from ultralytics import YOLO
import socket

app = Flask(__name__)
CORS(app)  # ✅ this allows requests from any origin
model = YOLO("best.pt")

# ================== ESP32 UDP Settings ==================
ESP32_IP = "10.0.0.14"   # replace with your ESP32 IP
ESP32_PORT = 12345
sock = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)


# ================== Mapping ==================
gesture_to_command = {
     "L": "f",       # forward
    "N": "b",  # backward
    "G": "l",      # left
    "H": "l",      # left
    "A": "r",  # right
    "D": "r",  # right
    "K": "s",       # stop
    "S": "s",       # stop
    "W": "c",       # close grip
    "O": "o",       # open grip
    "X": "x", # rotate left
    "Y": "z", # rotate Right
    "E": "y"          # rotate center
}

def send_command_for_gesture(gesture_label):
    """
    Maps a gesture label to a command and sends it to the ESP32 if mapped.
    """
    if gesture_label in gesture_to_command:
        command = gesture_to_command[gesture_label]
        sock.sendto(command.encode(), (ESP32_IP, ESP32_PORT))
        print(f"Sent: {command} for gesture: {gesture_label}")

@app.route("/process", methods=["POST"])
def process():
    data = request.json["image"]
    img_data = base64.b64decode(data.split(",")[1])
    np_arr = np.frombuffer(img_data, np.uint8)
    frame = cv2.imdecode(np_arr, cv2.IMREAD_COLOR)

    results = model(frame)
    detections = []
    for box in results[0].boxes:
        x1, y1, x2, y2 = box.xyxy[0].tolist()
        cls = results[0].names[int(box.cls)]
        conf = float(box.conf)
        detections.append({
            "class": cls, "confidence": round(conf, 2),
            "x1": int(x1), "y1": int(y1),
            "x2": int(x2), "y2": int(y2)
        })
    send_command_for_gesture(cls)
    return jsonify({"detections": detections})
    

if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)

