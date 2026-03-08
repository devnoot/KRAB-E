#ifndef LEG_H
#define LEG_H

#include <Arduino.h>
#include <Servo.h>

class Leg {
  private:
    Servo servos[3]; // 0: Coxa, 1: Femur, 2: Tibia
    int pins[3];

  public:
    Leg(int servo_pins[3]);
}

#endif
