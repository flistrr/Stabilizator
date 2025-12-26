#include <Arduino.h>
#include <Servo.h>

class UnitControl {
  private:
    Servo sv1, sv2, sv3;

  public:
    void attach(int p1, int p2, int p3) {
      sv1.attach(p1);
      sv2.attach(p2);
      sv3.attach(p3);
    }

    void move(float x, float y, float z) {
      int val1 = constrain((int)x, -90, 90);
      int val2 = constrain((int)y, -90, 90);
      int val3 = constrain((int)z, -90, 90);

      sv1.write(90 + val1);
      sv2.write(90 + val2);
      sv3.write(90 + val3);
    }
};