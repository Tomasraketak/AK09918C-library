/*
  AK09918C Magnetometer Example
  -----------------------------
  Demonstrates how to read and calibrate data from the AK09918C 3-axis magnetometer.
  This example applies both hard-iron offset and soft-iron correction matrix,
  then computes the heading (azimuth) corrected by local magnetic declination.

  Author: Tomas Michal / VoltinoLabs
  License: MIT
*/

#include <Wire.h>
#include <AK09918C.h>
#include <math.h>

AK09918C mag;

// --- Hard-iron offset (static bias correction) ---
float magOffset[3] = {-44.96, 9.21, -36.31}; // [µT] X, Y, Z

// --- Soft-iron correction matrix (3x3) ---
float magSoftIron[3][3] = {
  {0.961, 0.004, -0.018},
  {0.004, 0.998, 0.128},
  {-0.018, 0.128, 1.059}
};

// --- Calibrated magnetic field strength (for sanity check) ---
float magFieldNorm = 49.72; // [µT]

// --- Local magnetic declination angle (positive = East) ---
float declinationAngle = 5.02; // degrees (example: Czech Republic 2025 ≈ +5.02°E)

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Starting AK09918C example...");
  delay(500);

  // Samostatná (standalone) inicializace I2C sběrnice
  if (!mag.beginI2C()) {
    Serial.println("Error: AK09918C not found!");
    while (1);
  }

  // Nastavení rychlosti čtení na 100 Hz pomocí nového enumu
  // Další možnosti: ODR_10HZ, ODR_20HZ, ODR_50HZ
  mag.setODR(ODR_100HZ);
  
  Serial.println("AK09918C initialized.");
}

void loop() {
  // readData() má v sobě early-exit, takže neblokuje sběrnici zbytečně
  if (mag.readData()) {
    // --- Remove hard-iron offset ---
    float x = mag.x - magOffset[0];
    float y = mag.y - magOffset[1];
    float z = mag.z - magOffset[2];

    // --- Apply soft-iron correction matrix ---
    float mx = magSoftIron[0][0] * x + magSoftIron[0][1] * y + magSoftIron[0][2] * z;
    float my = magSoftIron[1][0] * x + magSoftIron[1][1] * y + magSoftIron[1][2] * z;
    float mz = magSoftIron[2][0] * x + magSoftIron[2][1] * y + magSoftIron[2][2] * z;

    // --- Compute magnetic field magnitude ---
    float magStrength = sqrt(mx * mx + my * my + mz * mz);

    // --- Compute magnetic heading (relative to magnetic north) ---
    float heading = atan2(my, mx) * 180.0 / PI;
    if (heading < 0) heading += 360.0;

    // --- Apply magnetic declination to get true north ---
    heading += declinationAngle;
    if (heading >= 360.0) heading -= 360.0;

    // --- Print results ---
    Serial.print("MX: "); Serial.print(mx, 2);
    Serial.print("  MY: "); Serial.print(my, 2);
    Serial.print("  MZ: "); Serial.print(mz, 2);
    Serial.print("  | Mag: "); Serial.print(magStrength, 2);
    Serial.print(" µT  | Heading (true north): ");
    Serial.print(heading, 1);
    Serial.println("°");

    // --- Optional: calibration check ---
    float deviation = fabs(magStrength - magFieldNorm);
    if (deviation > 5) {
      Serial.print("! Warning: magnetic field deviation: ");
      Serial.print(deviation, 2);
      Serial.println(" µT");
    }
  }

  // Zkráceno na 10 ms, abychom stíhali číst 100x za vteřinu
  delay(10);
}