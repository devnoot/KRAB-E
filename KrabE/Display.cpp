#include "Display.h"

// spells DONE
const uint8_t Display::SEG_DONE[4] = {
  SEG_B | SEG_C | SEG_D | SEG_E | SEG_G,           
  SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,   
  SEG_C | SEG_E | SEG_G,                           
  SEG_A | SEG_D | SEG_E | SEG_F | SEG_G            
};

Display::Display(byte clkPin, byte dioPin) : tm(clkPin, dioPin) {}

void Display::testSimple() {
  tm.setBrightness(7);
  tm.showNumberDec(8888);
}

void Display::testComplete() {
    uint8_t data[] = { 0xff, 0xff, 0xff, 0xff };
    uint8_t blank[] = { 0x00, 0x00, 0x00, 0x00 };
    
    tm.setBrightness(0x0f);
    tm.setSegments(data);
    delay(TEST_DELAY);

    // Selectively set different digits
    for(int i = 0; i < 4; i++) data[i] = tm.encodeDigit(i);
    tm.setSegments(data);
    delay(TEST_DELAY);

    tm.clear();
    tm.setSegments(data+2, 2, 2);
    delay(TEST_DELAY);

    // Show decimal numbers with/without leading zeros
    tm.showNumberDec(0, false); 
    delay(TEST_DELAY);
    tm.showNumberDec(0, true);
    delay(TEST_DELAY);
    
    tm.showNumberDec(301, false);
    delay(TEST_DELAY);
    
    tm.clear();
    tm.showNumberDec(14, false, 2, 1);
    delay(TEST_DELAY);

    tm.showNumberDec(-1, false);
    delay(TEST_DELAY);
    
    tm.clear();
    tm.showNumberDec(-5, false, 3, 0);
    delay(TEST_DELAY);
    
    tm.showNumberHexEx(0x2c);
    delay(TEST_DELAY);
    
    tm.clear();
    tm.showNumberHexEx(0xd1, 0, true, 2);
    delay(TEST_DELAY);

    for(int k = 0; k <= 4; k++) {
        tm.showNumberDecEx(0, (0x80 >> k), true);
        delay(TEST_DELAY);
    }

    for(int k = 0; k < 4; k++) data[k] = 0xff;
    for(int k = 0; k < 7; k++) {
        tm.setBrightness(k);
        tm.setSegments(data);
        delay(TEST_DELAY);
    }

    for(int k = 0; k < 4; k++) {
        tm.setBrightness(7, false);
        tm.setSegments(data);
        delay(TEST_DELAY);
        tm.setBrightness(7, true);
        tm.setSegments(data);
        delay(TEST_DELAY);
    }

    tm.setSegments(SEG_DONE);

    delay(TEST_DELAY);
    tm.setSegments(blank);
}

void Display::showNumber(int num) {
    tm.showNumberDec(num);
}

void Display::setSegments(uint8_t segments[], uint8_t length = 4, uint8_t pos = 0) {
    tm.setSegments(segments, length, pos);
}
