# MPU Airplane (ESP32 + MPU6050)

Real-time 3D flight and vehicle telemetry simulator driven by an **ESP32** and **MPU6050** 6-axis IMU streaming orientation over the browser **Web Serial API**.

## How the Code Works

### 1. Firmware (`airplane_code/airplane_code.ino`)
1. **Startup Calibration (`setup`):**
   - Initializes the MPU6050 over I2C (`±4G` accelerometer range, `±500°/s` gyroscope range, `21 Hz` digital low-pass filter).
   - Waits 1.5 seconds while stationary, averages **500 samples** across all 6 axes (subtracting `9.81 m/s²` gravity from the Z-axis accelerometer) to compute resting bias offsets, then prints `# Ready`.
2. **Sensor Fusion (`loop`, ~50 Hz / 20 ms):**
   - Subtracts calibration offsets and converts gyro rates from `rad/s` to `deg/s` (`* 57.2958`).
   - Computes **Pitch** and **Roll** using a **complementary filter** blending `96%` integrated gyroscope data with `4%` accelerometer tilt (`atan2`).
   - Integrates **Yaw** from Z-axis angular velocity with a `±0.5 °/s` deadband to reduce resting drift.
   - Streams `pitch,roll,yaw` over USB Serial at `115200` baud and resets `yaw = 0` whenever `'r'` or `'R'` is received.

### 2. 3D Web Visualizer (`mpu_airplane.html`)
- Built with **Three.js (`r128`)** in a single self-contained HTML file—no build tools or backend required.
- Uses `navigator.serial.requestPort()` (Web Serial API at `115200` baud, filtered for common ESP32 USB-UART chips: CP210x `0x10C4`, CH340 `0x1A86`, FTDI `0x0403`, Espressif `0x303A`).
- Smoothly interpolates incoming `pitch,roll,yaw` angles onto the active 3D model, drives forward motion along the current yaw heading with a chase camera, and renders an endless synthwave grid, skyline, starfield, and horizon sun.
- Includes a HUD (`// NEURAL FLIGHT LINK`) to **Connect ESP32**, **Reset Yaw**, and switch live between a **Jet** (with animated exhaust flames) and a **Bike** (light-cycle with spinning wheels, steering, and a glowing trail).

---

## Setup

### Hardware Wiring (ESP32 ↔ MPU6050)

| MPU6050 Pin | ESP32 Pin | Notes |
| :--- | :--- | :--- |
| `VCC` | `3.3V` | Power |
| `GND` | `GND` | Ground |
| `SDA` | `GPIO 21` | Default ESP32 I2C SDA |
| `SCL` | `GPIO 22` | Default ESP32 I2C SCL |

### Software Requirements
- **Arduino IDE** with the **ESP32** board package installed
- Libraries (install via Arduino Library Manager):
  - `Adafruit MPU6050`
  - `Adafruit Unified Sensor`
- A **Chromium-based browser** (Chrome, Edge, Brave, or Opera) with Web Serial support and internet access to load Three.js (`cdnjs.cloudflare.com`)

### Flash the ESP32
1. Open `airplane_code/airplane_code.ino` in the **Arduino IDE**.
2. Select your ESP32 board and USB port under **Tools**.
3. Click **Upload**.
4. **Close the Arduino Serial Monitor** before opening the browser simulator (only one app can hold the serial port at a time).

---

## How to See It in Action

1. Place the ESP32 + MPU6050 breadboard **flat and still** on your desk.
2. Serve or open `mpu_airplane.html` in Chrome/Edge:
   ```bash
   python3 -m http.server 8000
   ```
   Then open `http://localhost:8000/mpu_airplane.html` *(you can also open the HTML file directly in Chrome/Edge)*.
3. Click **Connect ESP32** in the top-left HUD and pick your ESP32's serial port.
4. Wait ~2 seconds while the status displays `SYS: CALIBRATING...` followed by `SYS: READY`.
5. Tilt, roll, and rotate the breadboard to fly the jet—or click **Bike** to switch vehicles and **Reset Yaw** anytime to recenter your heading.
