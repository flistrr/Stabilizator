#include <Arduino.h>
#include <Wire.h>

class MpuSensor
{
private:
    const int MPU_ADDR = 0x68;
    float accErrX, accErrY;
    float gyroErrX, gyroErrY, gyroErrZ;
    float angleAccX, angleAccY;
    float angleGyroX, angleGyroY;
    float roll, pitch, yaw;
    unsigned long prevTime;

    void calculateError()
    {
        float sumAccX = 0, sumAccY = 0;
        float sumGyroX = 0, sumGyroY = 0, sumGyroZ = 0;

        for (int i = 0; i < 200; i++)
        {
            Wire.beginTransmission(MPU_ADDR);
            Wire.write(0x3B);
            Wire.endTransmission(false);
            Wire.requestFrom(MPU_ADDR, 6, true);

            float ax = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;
            float ay = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;
            float az = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;

            sumAccX += atan(ay / sqrt(pow(ax, 2) + pow(az, 2))) * 180 / PI;
            sumAccY += atan(-1 * ax / sqrt(pow(ay, 2) + pow(az, 2))) * 180 / PI;
            delay(4);
        }
        accErrX = sumAccX / 200;
        accErrY = sumAccY / 200;

        for (int i = 0; i < 200; i++)
        {
            Wire.beginTransmission(MPU_ADDR);
            Wire.write(0x43);
            Wire.endTransmission(false);
            Wire.requestFrom(MPU_ADDR, 6, true);

            sumGyroX += (int16_t)(Wire.read() << 8 | Wire.read()) / 131.0;
            sumGyroY += (int16_t)(Wire.read() << 8 | Wire.read()) / 131.0;
            sumGyroZ += (int16_t)(Wire.read() << 8 | Wire.read()) / 131.0;
            delay(4);
        }
        gyroErrX = sumGyroX / 200;
        gyroErrY = sumGyroY / 200;
        gyroErrZ = sumGyroZ / 200;
    }

public:
    void init()
    {
        Wire.begin();
        Wire.beginTransmission(MPU_ADDR);
        Wire.write(0x6B);
        Wire.write(0x00);
        Wire.endTransmission(true);

        delay(100);
        calculateError();
        prevTime = millis();
    }

    void update()
    {
        Wire.beginTransmission(MPU_ADDR);
        Wire.write(0x3B);
        Wire.endTransmission(false);
        Wire.requestFrom(MPU_ADDR, 6, true);

        float ax = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;
        float ay = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;
        float az = (int16_t)(Wire.read() << 8 | Wire.read()) / 16384.0;

        angleAccX = (atan(ay / sqrt(pow(ax, 2) + pow(az, 2))) * 180 / PI) - accErrX;
        angleAccY = (atan(-1 * ax / sqrt(pow(ay, 2) + pow(az, 2))) * 180 / PI) - accErrY;

        Wire.beginTransmission(MPU_ADDR);
        Wire.write(0x43);
        Wire.endTransmission(false);
        Wire.requestFrom(MPU_ADDR, 6, true);

        float gx = ((int16_t)(Wire.read() << 8 | Wire.read()) / 131.0) - gyroErrX;
        float gy = ((int16_t)(Wire.read() << 8 | Wire.read()) / 131.0) - gyroErrY;
        float gz = ((int16_t)(Wire.read() << 8 | Wire.read()) / 131.0) - gyroErrZ;

        unsigned long currTime = millis();
        float dt = (currTime - prevTime) / 1000.0;
        prevTime = currTime;

        angleGyroX += gx * dt;
        angleGyroY += gy * dt;
        yaw += gz * dt;

        roll = 0.96 * angleGyroX + 0.04 * angleAccX;
        pitch = 0.96 * angleGyroY + 0.04 * angleAccY;

        angleGyroX = roll;
        angleGyroY = pitch;

        while (yaw > 180)
            yaw -= 360;
        while (yaw < -180)
            yaw += 360;
    }

    float getRoll() { return roll; }
    float getPitch() { return pitch; }
    float getYaw() { return yaw; }
};