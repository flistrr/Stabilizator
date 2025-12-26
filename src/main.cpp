#include <Arduino.h>
#include "RotationRead.h"
#include "RotationWrite.h"

SensorMPU imu;
UnitControl motors;

#define P_R 12
#define P_P 7
#define P_Y 2

void setup() {
  Serial.begin(9600);
  motors.attach(P_R, P_P, P_Y);
  imu.begin();
}

void loop() {
  imu.tick();
  
  float r = imu.getX();
  float p = imu.getY();
  float y = imu.getZ();

  motors.move(r, p, y);

  Serial.print(r);
  Serial.print(" | ");
  Serial.print(p);
  Serial.print(" | ");
  Serial.println(y);
}