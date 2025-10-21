# 🦾 ABLE SIGN

<div align="center">

### 🧠 Tech Stack

<img src="https://skillicons.dev/icons?i=python,flask,arduino,html,css,js" height="50">  <img src="https://raw.githubusercontent.com/ultralytics/assets/main/logo/ultralytics-black.svg" height="45">  <img src="https://raw.githubusercontent.com/ultralytics/assets/main/logo/yolo.svg" height="45">

</div>

---

## 🚀 Project Overview

**ABLE SIGN** is an innovative AI-driven system that allows control of an **excavator vehicle using hand sign gestures**.
Built with **Flask, YOLO, and Python**, this project uses a **custom-trained YOLO model** trained on **26 unique hand signs** to interpret real-time gestures and communicate with an **ESP32 board** for precise excavator movement control.

🔍 **Core Features:**

* Trained YOLO model for 26 sign gestures
* Real-time gesture detection and control
* Flask backend for smooth API communication
* ESP32 microcontroller integration for motor actuation
* Web-based interface for control visualization

---

## ⚙️ Instructions

### 1️⃣ Clone the Repository

Clone the project to your local machine:

```html
git clone https://github.com/yourusername/ABLE-SIGN.git
```
Move to the cloned repository
```html
cd ABLE-SIGN
```
---

### 2️⃣ Flash the ESP32 Board

Upload the provided `espcode.ino` file to your **ESP32** board using the **Arduino IDE**.

<!-- ```html
# Open the .ino file and upload it to your ESP32 board
``` -->

---

### 3️⃣ Run a Local HTTP Server

In the project folder, run a local web server to serve the frontend:

```html
python -m http.server 8000
```

This starts a local server on [http://localhost:8000](http://localhost:8000)

---

### 4️⃣ Configure Flask & Run the Backend

Open the `app.py` file and **update the ESP32 IP address** inside the code.

Then execute the Flask server:

```html
python app.py
```

---

### 5️⃣ Launch the Web Interface

Now open your browser and visit:

```html
http://localhost:8000/index.html
```

From here, you can control your excavator using sign gestures detected by your trained YOLO model. 🦾

---
## 🖥️ User Interface Preview

<p align="center">
  <img src="assets/UI.png" alt="ABLE SIGN UI Preview" width="800">
</p>

---
## 🧩 Hardware Architecture Overview

![Project UI](assets/Circuit%20Schematic.jpg)


## 👨‍💻 Contributors

| Name                                                       | GitHub                               |
| ---------------------------------------------------------- | ------------------------------------ |
| 🧠 [Ashiqur Rahman Saron](https://github.com/AshiqurSaron) | Lead Developer, AI Model Trainer     |
| ⚙️ [Foysal Ahmed Niloy](https://github.com/FoysalNiloy)    | Hardware Integration & ESP32 Control |
| 💡 [Soumodip Madhu](https://github.com/SoumodipMadhu)      | Project Integration              |

---

## 🧪 Tech Stack Summary

| Component         | Technology            |
| ----------------- | --------------------- |
| **Frontend**      | HTML, CSS, JS         |
| **Backend**       | Python Flask          |
| **AI Model**      | YOLO (Ultralytics)    |
| **Hardware**      | ESP32 Microcontroller |
| **Communication** | WiFi (Flask ↔ ESP32)  |


