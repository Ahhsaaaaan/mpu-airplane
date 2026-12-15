# MPU Airplane (ESP32 + MPU6050)

Real-time 3D telemetry simulator controlled by an **ESP32** and **MPU6050** IMU over the **Web Serial API**.

## Contents

- `airplane_code/airplane_code.ino` — Calibrates the MPU6050, runs a complementary filter for `pitch`, `roll`, and `yaw`, and streams angles at `115200` baud (send `'r'` to reset yaw).
- `mpu_airplane.html` — Three.js browser visualizer (jet and bike modes) driven via Web Serial.
