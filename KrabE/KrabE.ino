#include "Display.h"
#include "KrabEControllerData.h"
#include "SerialTransfer.h"
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <SPI.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Declaration for an SSD1306 display connected to I2C (SDA, SCL pins)
#define OLED_RESET     -1 // Reset pin # (or -1 if sharing Arduino reset pin)
                          //
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
 
uint8_t blank[] = { 0x00, 0x00, 0x00, 0x00 };
uint8_t clear[] = { 0x00 };

const byte LEFT_STICK_DEADZONE = 128;
const byte RIGHT_STICK_DEADZONE = 128;

const byte chrA = 0b01110111;  // A
const byte chrB = 0b01111100;  // b
const byte chrX = 0b01110110;  // X
const byte chrY = 0b01101110;  // y
const byte chrO = 0b00111111;  // O
const byte chrL = 0b00111000;  // L
const byte chrR = 0b01010000;  // r
const byte chr1 = 0b00000110;  // 1
const byte chr2 = 0b01011011;  // 2
const byte chrS = 0b01101101;  // S
const byte chrE = 0b01111001;  // E
const byte chrT = 0b01111000;  // t
const byte chrSQ = 0b01100011; // SQUARE
const byte chrTR = 0b01100011; // TRIANGLE

const byte TEST_DELAY = 1000;

const byte LCD_CLK_PIN = 2;
const byte LCD_DIO_PIN = 3;
const byte AUX_LCD_CLK_PIN = 4;
const byte AUX_LCD_DIO_PIN = 5;
const byte S_LCD_CLK_PIN = 6;
const byte S_LCD_DIO_PIN = 7;

Display mainDisplay(LCD_CLK_PIN, LCD_DIO_PIN);        // used to display ABXY
Display auxDisplay(AUX_LCD_CLK_PIN, AUX_LCD_DIO_PIN); // used to display L1/R1
Display sDisplay(S_LCD_CLK_PIN, S_LCD_DIO_PIN);       // used to display Dpad

KrabEControllerData rx;
SerialTransfer tx;

void setup() {
  Serial.begin(9600);      //RX0/TX0
  Serial1.begin(9600);   //RX1/TX1, connected to ESP32 Controller Receiver
                        
                        
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }

  delay(500);

  display.clearDisplay();
  display.setTextSize(4);
  display.setTextColor(WHITE);
  display.setCursor(0, 10);
  // Display static text
  display.println("hello");
  display.display();

  Serial.begin("Running main display test suite...");
  mainDisplay.testComplete();
  Serial.begin("Running aux display test suite...");
  auxDisplay.testComplete();
  Serial.begin("Running s display test suite...");
  sDisplay.testComplete();
  tx.begin(Serial1);
}

void loop() {
  if (Serial1.available()) {
    if (tx.available()) {
      tx.rxObj(rx);
      update();
    }
  }
  delay(10);
}

void update() {
  checkSticks();
  checkDPad();
  checkMiscButtons();
  checkButtons();
}

void checkButtons() {

  // A
  if (rx.buttons & 0x01) {
    uint8_t data[] = { chrA };
    mainDisplay.setSegments(data, 1, 0);
  } else {
    mainDisplay.setSegments(clear, 1, 0);
  }

  // B
  if (rx.buttons & 0x02) {
    uint8_t data[] = { chrB };
    mainDisplay.setSegments(data, 1, 1);
  } else {
    mainDisplay.setSegments(clear, 1, 1);
  }

  // X
  if (rx.buttons & 0x04) {
    uint8_t data[] = { chrX };
    mainDisplay.setSegments(data, 1, 2);
  } else {
    mainDisplay.setSegments(clear, 1, 2);
  }

  // Y
  if (rx.buttons & 0x08) {
    uint8_t data[] = { chrY };
    mainDisplay.setSegments(data, 1, 3);
  } else {
    mainDisplay.setSegments(clear, 1, 3);
  }

  // L1
  if (rx.buttons & 0x10) {
    uint8_t data[] = { chrL, chr1 };
    auxDisplay.setSegments(data, 1, 0);
  } else {
    auxDisplay.setSegments(clear, 1, 0);
    auxDisplay.setSegments(clear, 1, 1);
  }

  // R1
  if (rx.buttons & 0x20) {
    uint8_t data[] = { chrR, chr1 };
    auxDisplay.setSegments(data, 1, 2);
  } else {
    auxDisplay.setSegments(clear, 1, 2);
    auxDisplay.setSegments(clear, 1, 3);
  }

}

// PS5 stick range 
// -512 = Full up / left
//  511 = Full down/right
void checkSticks() {
  // Left stick
  // y-axis
  if (rx.ly < -LEFT_STICK_DEADZONE) {
    return;
  } else if (rx.ly > LEFT_STICK_DEADZONE) {
    return;
  }
  // x-axis
  if (rx.lx < -LEFT_STICK_DEADZONE) {
    return;
  } else if (rx.lx > LEFT_STICK_DEADZONE) {
    return;
  }

  // Right stick
  // y-axis
  if (rx.ry < -RIGHT_STICK_DEADZONE) {
    return;
  } else if (rx.ry > RIGHT_STICK_DEADZONE) {
    return;
  }
  // x-axis
  if (rx.rx < -RIGHT_STICK_DEADZONE) {
    return;
  } else if (rx.rx > RIGHT_STICK_DEADZONE) {
    return;
  }

 }

void checkMiscButtons() {
  // SELECT
  if (rx.misc & 0x01) {
    //uint8_t data[] = { chrS, chrE, chrL };
    return;
  }
  // START
  if (rx.misc & 0x02) {
    //uint8_t data[] = { chrS, chrT, chrA };
    return;
  }
  // PS Button
  if (rx.misc & 0x04) {
    //Serial.println("[PS]");
    return;
  }
}

void checkDPad() {
  // Up
  if (rx.dpad & 0x01) {
    uint8_t data[] = { chrA };
    sDisplay.setSegments(data, 1, 0);
  } else {
    sDisplay.setSegments(clear, 1, 0);
  }
  // Down
  if (rx.dpad & 0x02) {
    uint8_t data[] = { chrA };
    sDisplay.setSegments(data, 1, 1);
  } else {
    sDisplay.setSegments(clear, 1, 1);
  }
  // Left
  if (rx.dpad & 0x04) {
    uint8_t data[] = { chrL };
    sDisplay.setSegments(data, 1, 2);
  } else {
    sDisplay.setSegments(clear, 1, 2);
  }
  // Right
  if (rx.dpad & 0x08) {
    uint8_t data[] = { chrR };
    sDisplay.setSegments(data, 1, 3);
  } else {
    sDisplay.setSegments(clear, 1, 3);
  }
}
