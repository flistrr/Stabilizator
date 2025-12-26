#include <Arduino.h>
#include "MPU.h"
#include "ServoHandler.h"

MpuSensor sensor;
ServoHandler servos;

const int PIN_ROLL = 11;
const int PIN_PITCH = 9;
const int PIN_YAW = 8;

void setup() {
    Serial.begin(9600);
    servos.init(PIN_ROLL, PIN_PITCH, PIN_YAW);
    sensor.init();
}

void loop() {
    sensor.update();
    
    float r = sensor.getRoll();
    float p = sensor.getPitch();
    float y = sensor.getYaw();

    servos.write(r, p, y);

    Serial.print(r);
    Serial.print(" / ");
    Serial.print(p);
    Serial.print(" / ");
    Serial.println(y);
}