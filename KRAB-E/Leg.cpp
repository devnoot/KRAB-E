#include "Leg.h"

enum Joint { COXA = 0, FEMUR = 1, TIBIA = 2 };

Leg::Leg(int servo_pins[3]) {
    for (int i = 0; i < 3; i++) {
        pins[i] = servo_pins[i];
    }
}

void Leg::init() {
    for (int i = 0; i < 3; i++) {
        servos[i].attach(pins[i]);
    }
}

void Leg::setPose(int c, int f, int t) {
    servos[COXA].write(c);
    servos[FEMUR].write(f);
    servos[TIBIA].write(t);
}