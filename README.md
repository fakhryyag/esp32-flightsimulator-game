# ✈️ ESP32 3D Flight Simulator

A 3D flight simulator web game built with WebGL (Three.js). It supports real-time controls using an ESP32 with an MPU6050 gyroscope sensor over WebSockets, as well as traditional keyboard and mouse controls.

---

## ✨ Features
* **Dual Control Modes:** Fly using physical ESP32 gyroscope tilt controls or Keyboard & Mouse.
* **Plane & Environment Customization:** Select different plane models, ambient lighting/time of day (Sunset, etc.), and explore a full 3D city environment.
* **Graphics & Calibration:** Adjustable graphics quality (HD), brightness controls, and one-click sensor zero-calibration directly from the UI.
* **HUD & Navigation:** Real-time display for speed, altitude, health, score, and an active mini-radar.

---

## 🛠️ Tech Stack & Hardware
* **Hardware:** ESP32 Development Board, MPU6050 Gyroscope + Accelerometer
* **Firmware:** C++ (Arduino Framework), `Adafruit_MPU6050`, `WebSocketsServer`
* **Frontend:** HTML5, JavaScript, Three.js (WebGL)

---

## 🔌 Hardware Wiring (MPU6050 to ESP32)
* **VCC** -> 3.3V
* **GND** -> GND
* **SDA** -> GPIO 21
* **SCL** -> GPIO 22

---

## 🚀 How to Run

### 1. Flash the ESP32
1. Open the `/firmware` folder in Arduino IDE or VS Code (PlatformIO).
2. Install the required libraries: `Adafruit MPU6050` and `WebSockets`.
3. Upload the code to your ESP32 board.
4. Connect your PC/Mac Wi-Fi to the ESP32 Access Point.

### 2. Play the Game
1. Open the game in the `/game` folder (or launch it via GitHub Pages).
2. In the control menu on the left, set your **Input Mode** to ESP32 (or keep Keyboard/Mouse).
3. Enter your ESP32 WebSocket URL (default: `ws://192.168.4.1:81`), click **Connect**, calibrate your position, and take off!
   
