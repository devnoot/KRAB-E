#ifndef HEXAPOD_H
#define HEXAPOD_H

#include <Arduino.h>
#include "Leg.h"

enum LegIndex { FRONT_L, FRONT_R, MID_L, MID_R, BACK_L, BACK_R };
enum ServoIndex { COXA, FEMUR, TIBIA };

class Hexapod {
  private:
    String _name;
    Leg _legs[6];

  public:
    Hexapod(String name, int pins[6][3]);
    void init();
    void identify();
}

#endif
