/*
  AK09918C Magnetometer - MotionCal Example
  ------------------------------------------
  This example demonstrates how to stream calibrated magnetic field data
  to the MotionCal tool for calibration.

  MotionCal (by PJRC, part of the Madgwick/AHRS toolset) is used to
  visualize and calibrate magnetometer offsets and soft-iron distortions.
  
  How to use:
  1. Upload this sketch to your Arduino board.
  2. Open the Serial Monitor and make sure the baud rate is set to 115200.
  3. Open the MotionCal.exe tool (Windows) or MotionCal.app (macOS).
  4. Select the correct COM port and press "Start".
  5. Move the board in all directions (full 3D rotation) until MotionCal
     shows a nice sphere in all axes and the status becomes “Calibrated”.
  6. Save the offsets shown at the bottom of MotionCal and apply them
     in your project to get accurate heading readings.

  Note:
  This example only sends magnetometer data. The accelerometer and gyro
  values are set to zero but kept in the data structure for compatibility
  with MotionCal.
*/

#include <Wire.h>
#include <AK09918C.h>

AK09918C mag;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Start");
  delay(1000);

  // Bezpečná inicializace modulu
  if (!mag.beginI2C()) {
    Serial.println("AK09918C not found!");
    while (1);
  }

  // Set Output Data Rate (ODR) to 100 Hz
  mag.setODR(ODR_100HZ);
  Serial.println("AK09918C initialized!");
}

void loop() {
  // Check if new data is available
  if (mag.readData()) {
    // Send raw data (for MotionCal compatibility)
    // MotionCal expects 9 values: ax, ay, az, gx, gy, gz, mx, my, mz
    // Here we send zeros for accel/gyro since this example only uses magnetometer.
    Serial.print("Raw:0,0,0,0,0,0,");  
    Serial.print(int(mag.x * 10)); Serial.print(",");
    Serial.print(int(mag.y * 10)); Serial.print(",");
    Serial.println(int(mag.z * 10));

    // Send data in "Uni" format as floating point values
    Serial.print("Uni:0.0,0.0,0.0,0.0,0.0,0.0,");
    Serial.print(mag.x / 1000.0, 4); Serial.print(",");
    Serial.print(mag.y / 1000.0, 4); Serial.print(",");
    Serial.println(mag.z / 1000.0, 4);
  }

  // Zpoždění 10 ms (odpovídá 100 Hz updatům)
  delay(10);
}