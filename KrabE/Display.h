#pragma once
#include <Arduino.h>
#include <TM1637Display.h>

class Display {
  private:
    TM1637Display tm;
    const byte TEST_DELAY = 2000;
    static const uint8_t SEG_DONE[4];

  public:
    Display(byte clkPin, byte dioPin);
    void testSimple();
    void testComplete();
    void showNumber(int num);
    void setSegments(uint8_t segments[], uint8_t length = 4, uint8_t pos = 0);
};