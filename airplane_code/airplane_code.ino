#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

// Calibration offsets (resting errors for all 6 axes)
float offAx = 0, offAy = 0, offAz = 0;
float offGx = 0, offGy = 0, offGz = 0;

// Final angles in degrees
float pitch = 0;
float roll = 0;
float yaw = 0;

unsigned long lastTime = 0;

void setup() {
  Serial.begin(115200);
  while (!Serial) delay(10);

  if (!mpu.begin()) {
    Serial.println("# MPU6050 not found!");
    while (1) delay(10);
  }

  mpu.setAccelerometerRange(MPU6050_RANGE_4_G);
  mpu.setGyroRange(MPU6050_RANGE_500_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);

  Serial.println("# Calibrating... keep breadboard flat and still");
  delay(1500);

  const int samples = 500;
  for (int i = 0; i < samples; i++) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);

    offAx += a.acceleration.x;
    offAy += a.acceleration.y;
    offAz += (a.acceleration.z - 9.81);
    offGx += g.gyro.x;
    offGy += g.gyro.y;
    offGz += g.gyro.z;
    delay(3);
  }

  offAx /= samples;
  offAy /= samples;
  offAz /= samples;
  offGx /= samples;
  offGy /= samples;
  offGz /= samples;

  lastTime = millis();
  Serial.println("# Ready");
}

void loop() {
  if (Serial.available() > 0) {
    char cmd = Serial.read();
    if (cmd == 'r' || cmd == 'R') {
      yaw = 0;
    }
  }

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  unsigned long now = millis();
  float dt = (now - lastTime) / 1000.0;
  lastTime = now;

  // 1. Calibrate all 6 sensor readings
  float ax = a.acceleration.x - offAx;
  float ay = a.acceleration.y - offAy;
  float az = a.acceleration.z - offAz;

  float gx = (g.gyro.x - offGx) * 57.2958;
  float gy = (g.gyro.y - offGy) * 57.2958;
  float gz = (g.gyro.z - offGz) * 57.2958;

  // 2. Pitch (unchanged from Stage 2)
  float accelPitch = atan2(ay, az) * 57.2958;
  pitch = 0.96 * (pitch + gx * dt) + 0.04 * accelPitch;

  // 3. Roll (new: Gyro Y + Gravity X/Z)
  float accelRoll = atan2(-ax, az) * 57.2958;
  roll = 0.96 * (roll + gy * dt) + 0.04 * accelRoll;

  // 4. Yaw (unchanged from Stage 1)
  if (abs(gz) < 0.5) {
    gz = 0;
  }
  yaw += gz * dt;

  // Send all 3 angles separated by commas: pitch,roll,yaw
  Serial.print(pitch, 2);
  Serial.print(",");
  Serial.print(roll, 2);
  Serial.print(",");
  Serial.println(yaw, 2);

  delay(20);
}
