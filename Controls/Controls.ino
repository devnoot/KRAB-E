#include "ControllerHandler.h"
#include "SerialTransfer.h"

ControllerHandler handler;

// Wrapper functions for Bluepad32 callbacks
void onConnected(ControllerPtr ctl) { handler.addController(ctl); }
void onDisconnected(ControllerPtr ctl) { handler.removeController(ctl); }

void setup() {
    Serial.begin(115200);                           // to usb
    handler.init(Serial1, onConnected, onDisconnected);
    Serial.println("Ready to pair with bluetooth controller");
}

void loop() {
    handler.update();
    delay(10); // 100hz
}
