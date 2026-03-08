#include <Bluepad32.h>

ControllerPtr myControllers[BP32_MAX_CONTROLLERS];

int L_DEADZONE = 64;
int R_DEADZONE = 64;
int L2_DEADZONE = 16;
int R2_DEADZONE = 16;

void onConnectedController(ControllerPtr ctl) {
    bool foundEmptySlot = false;
    for (int i = 0; i < BP32_MAX_CONTROLLERS; i++) {
        if (myControllers[i] == nullptr) {
            myControllers[i] = ctl;
            foundEmptySlot = true;
            Serial.println("Controller connected!");
            break;
        }
    }
}

void onDisconnectedController(ControllerPtr ctl) {
    for (int i = 0; i < BP32_MAX_CONTROLLERS; i++) {
        if (myControllers[i] == ctl) {
            myControllers[i] = nullptr;
            Serial.println("Controller disconnected!");
            break;
        }
    }
}

void setup() {
    Serial.begin(115200);
    BP32.setup(onConnectedController, onDisconnectedController);
    Serial.println("--- KRAB-E CONTROLLER STATUS ---");
}

int lastLx = 0;
int lastLy = 0;
int lastRx = 0;
int lastRy = 0;
int lastL2 = 0;
int lastR2 = 0;

void loop() {
    BP32.update();

    for (int i = 0; i < BP32_MAX_CONTROLLERS; i++) {
        ControllerPtr c = myControllers[i];
        if (c && c->isConnected()) {

            // Left stick
            int lx = c->axisX();
            int ly = c->axisY(); 

            // Right Stick
            int rx = c->axisRX();
            int ry = c->axisRY();

            // Triggers (0 to 1023)
            int l2 = c->brake();
            int r2 = c->throttle();

            // 16 is the default deadzone threshold
            // this controller stinks so 64 it is
            if (abs(ly) > L_DEADZONE || abs(rx) > R_DEADZONE) {
              if (lx != lastLx) {
                Serial.printf("<LX:%d>", lx);
                lastLx = lx;
              }
              if (ly != lastLy) {
                Serial.printf("<LY:%d>", ly);
                lastLy = ly;
              }
              if (rx != lastRx) {
                Serial.printf("<RX:%d>", rx);
                lastRx = rx;
              }
              if (ry != lastRy) {
                Serial.printf("<RY:%d>", ry);
                lastRy = ry;
              }
            }

            // 32 is the deadzone threshold
            if (l2 > L2_DEADZONE || r2 > R2_DEADZONE) {
              if (l2 != lastL2) {
                Serial.printf("<L2:%d>", l2);
                lastL2 = l2;
              }
              if (r2 != lastR2) {
                Serial.printf("<R2:%d>", r2);
                lastR2 = r2;
              }
            }

            uint32_t buttons = c->buttons();
            if (buttons & BUTTON_A) Serial.println("<A>");
            if (buttons & BUTTON_B) Serial.println("<B>");
            if (buttons & BUTTON_X) Serial.println("<X>");
            if (buttons & BUTTON_Y) Serial.println("<Y>");
            if (buttons & BUTTON_SHOULDER_L) Serial.println("<L1>");
            if (buttons & BUTTON_SHOULDER_R) Serial.println("<R1>");

            uint16_t misc = c->miscButtons();
            if (misc & MISC_BUTTON_BACK)  Serial.println("<SELECT>");
            if (misc & MISC_BUTTON_START) Serial.println("<START>");

            uint8_t dpad = c->dpad();
            if (dpad & DPAD_UP)     Serial.println("<UP>");
            if (dpad & DPAD_DOWN)   Serial.println("<DOWN>");
            if (dpad & DPAD_LEFT)   Serial.println("<LEFT>");
            if (dpad & DPAD_RIGHT)  Serial.println("<RIGHT>");

        }
    }
    delay(20); // 50hz polling rate
}
