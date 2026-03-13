#pragma once
#include <Bluepad32.h>
#include <SerialTransfer.h>
#include "KrabEControllerData.h"

#define RXD2 16
#define TXD2 17

class ControllerHandler {
private:
    ControllerPtr        myControllers[BP32_MAX_CONTROLLERS];
    KrabEControllerData  controllerData;
    SerialTransfer       tx;
    
    // Deadzone thresholds
    const int L_DEADZONE = 64; 
    const int R_DEADZONE = 64;
    const int L2_DEADZONE = 64;
    const int R2_DEADZONE = 64;

    // Last sent values to prevent flooding serial
    int lastLx = 0, lastLy = 0, 
        lastRx = 0, lastRy = 0,
        lastL2 = 0, lastR2 = 0;
    
    uint16_t lastButtons = 0;
    uint8_t  lastDpad = 0;
    uint16_t lastMisc = 0;

    bool processButtons(ControllerPtr c);
    bool processSticks(ControllerPtr c);
    bool processTriggers(ControllerPtr c);

    bool hasChanged(int current, int &last);

public:
    ControllerHandler();
    void init(HardwareSerial &s, void (*onConnect)(ControllerPtr), void (*onDisconnect)(ControllerPtr));
    void update();
    void addController(ControllerPtr ctl);
    void removeController(ControllerPtr ctl);
};
