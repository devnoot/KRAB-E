#include "Hexapod.h"

Hexapod::Hexapod(String name, int pins[6][3]) :
  _name(name),
  _legs{
    Leg(pins[0]), Leg(pins[1]), Leg(pins[2]),
    Leg(pins[3]), Leg(pins[4]), Leg(pins[5])
  },
  {}


void Hexapod::init() {
  Serial.begin(9600);
  for (int i = 0; i < 6; i++) {
    _legs[i].init();
  }
}

void Hexapod::identify() {
  Serial.print("Hello. I am ");
  Serial.println(name);
}
