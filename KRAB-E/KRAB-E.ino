#include "Hexapod.h"

int pin_map[6][3] = {
  { 2, 3, 4 }, // FRONT_L
  { 5, 6, 7 }, // FRONT_R
  { 8, 9, 10 }, // MID_L
  { 11, 12, 13 }, // MID_R
  { 14, 15, 16 }, // BACK_L
  { 17, 18, 19 }, // BACK_R
};

const byte numChars = 32;
char recieved[numChars];
boolean newData = false;

// non blocking function to receive message from controller module
void receiveControlsMessage() {
  static boolean receiving = false;
  static byte ndx = 0;
  char startMarker = '<';
  char endMarker = '>';
  char rc;
  while (Serial.available() > 0 && newData == false) {
    rc = Serial.read();
    if (inProgress == true) {
      if (rc != endMarker) {
        received[ndx] = rc;
        ndx++;
      } else {
        received[ndx] = '\0';
        receiving = false;
        ndx = 0;
        newData = true;
      }
    } else if (rc == startMarker) {
      receiving = true;
    }
  }
}

Hexapod krab_e("Krab-E", pin_map);

void setup() {
  krab_e.identify();
  krab_e.init();
}

void loop() {}
