#include <Arduino.h>
#include <Servo.h>

class ServoHandler {
private:
    Servo sRoll;
    Servo sPitch;
    Servo sYaw;

public:
    void init(int pinR, int pinP, int pinY) {
        sRoll.attach(pinR);
        sPitch.attach(pinP);
        sYaw.attach(pinY);
    }

    void write(float r, float p, float y) {
        int valR = constrain(r, -90, 90);
        int valP = constrain(p, -90, 90);
        int valY = constrain(y, -90, 90);

        sRoll.write(90 + valR);
        sPitch.write(90 + valP);
        sYaw.write(90 + valY);
    }
};