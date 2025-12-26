#include <Arduino.h>
#include <Wire.h>

class SensorMPU {
  private:
    float offAx, offAy;
    float offGx, offGy, offGz;
    float angX, angY, angZ;
    float gAngX, gAngY;
    unsigned long tLast;
    const float kAlpha = 0.96;

    void calib() {
      float tAx = 0, tAy = 0;
      float tGx = 0, tGy = 0, tGz = 0;

      for (int k = 0; k < 100; k++) {
        Wire.beginTransmission(0x68);
        Wire.write(0x3B);
        Wire.endTransmission(false);
        Wire.requestFrom(0x68, 6, true);
        
        float rawX = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;
        float rawY = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;
        float rawZ = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;

        tAx += atan(rawY / sqrt(pow(rawX, 2) + pow(rawZ, 2))) * 180 / PI;
        tAy += atan(-1 * rawX / sqrt(pow(rawY, 2) + pow(rawZ, 2))) * 180 / PI;
        delay(3);
      }
      offAx = tAx / 100.0;
      offAy = tAy / 100.0;

      for (int k = 0; k < 100; k++) {
        Wire.beginTransmission(0x68);
        Wire.write(0x43);
        Wire.endTransmission(false);
        Wire.requestFrom(0x68, 6, true);
        
        tGx += (int16_t)(Wire.read() << 8 | Wire.read()) / 131.0;
        tGy += (int16_t)(Wire.read() << 8 | Wire.read()) / 131.0;
        tGz += (int16_t)(Wire.read() << 8 | Wire.read()) / 131.0;
        delay(3);
      }
      offGx = tGx / 100.0;
      offGy = tGy / 100.0;
      offGz = tGz / 100.0;
    }

  public:
    void begin() {
      Wire.begin();
      Wire.beginTransmission(0x68);
      Wire.write(0x6B);
      Wire.write(0);
      Wire.endTransmission(true);
      
      calib();
      tLast = millis();
    }

    void tick() {
      Wire.beginTransmission(0x68);
      Wire.write(0x3B);
      Wire.endTransmission(false);
      Wire.requestFrom(0x68, 6, true);
      
      float ax = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;
      float ay = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;
      float az = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;

      float accX = (atan(ay / sqrt(pow(ax, 2) + pow(az, 2))) * 180 / PI) - offAx;
      float accY = (atan(-1 * ax / sqrt(pow(ay, 2) + pow(az, 2))) * 180 / PI) - offAy;

      Wire.beginTransmission(0x68);
      Wire.write(0x43);
      Wire.endTransmission(false);
      Wire.requestFrom(0x68, 6, true);
      
      float gx = ((int16_t)(Wire.read() << 8 | Wire.read()) / 131.0) - offGx;
      float gy = ((int16_t)(Wire.read() << 8 | Wire.read()) / 131.0) - offGy;
      float gz = ((int16_t)(Wire.read() << 8 | Wire.read()) / 131.0) - offGz;

      float dt = (millis() - tLast) / 1000.0;
      tLast = millis();

      gAngX += gx * dt;
      gAngY += gy * dt;
      angZ += gz * dt;

      angX = kAlpha * gAngX + (1.0 - kAlpha) * accX;
      angY = kAlpha * gAngY + (1.0 - kAlpha) * accY;

      gAngX = angX;
      gAngY = angY;
      
      if (angZ > 180) angZ -= 360;
      if (angZ < -180) angZ += 360;
    }

    float getX() { return angX; }
    float getY() { return angY; }
    float getZ() { return angZ; }
};