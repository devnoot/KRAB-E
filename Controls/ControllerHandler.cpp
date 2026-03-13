#include "ControllerHandler.h"

ControllerHandler::ControllerHandler() {
  for (int i = 0; i < BP32_MAX_CONTROLLERS; i++)
    myControllers[i] = nullptr;
}

void ControllerHandler::init(HardwareSerial &s,
                             void (*onConnect)(ControllerPtr),
                             void (*onDisconnect)(ControllerPtr)) {
  s.begin(9600, SERIAL_8N1, RXD2, TXD2);
  tx.begin(s);
  BP32.setup(onConnect, onDisconnect);
}

void ControllerHandler::addController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_CONTROLLERS; i++) {
    if (myControllers[i] == nullptr) {
      myControllers[i] = ctl;
      Serial.println("Controller connected!");
      break;
    }
  }
}

void ControllerHandler::removeController(ControllerPtr ctl) {
  for (int i = 0; i < BP32_MAX_CONTROLLERS; i++) {
    if (myControllers[i] == ctl) {
      myControllers[i] = nullptr;
      Serial.println("Controller disconnected!");
      break;
    }
  }
}

bool ControllerHandler::hasChanged(int current, int &last) {
  if (current != last) {
    last = current;
    return true;
  }
  return false;
}

void ControllerHandler::update() {
  BP32.update();

  ControllerPtr c = myControllers[0];
  if (c && c->isConnected()) {

    bool isDirty = false;

    isDirty |= processSticks(c);
    isDirty |= processTriggers(c);
    isDirty |= processButtons(c);

    if (isDirty) {
      tx.sendDatum(controllerData);
    }
  }
}

bool ControllerHandler::processSticks(ControllerPtr c) {
  int16_t lx = c->axisX();
  int16_t ly = c->axisY();
  int16_t rx = c->axisRX();
  int16_t ry = c->axisRY();

  bool isDirty = false;

  if (abs(ly) > L_DEADZONE || abs(rx) > R_DEADZONE) {
    if (hasChanged(lx, lastLx)) {
      controllerData.lx = lx;
      isDirty = true;
    }
    if (hasChanged(ly, lastLy)) {
      controllerData.ly = ly;
      isDirty = true;
    }
    if (hasChanged(rx, lastRx)) {
      controllerData.rx = rx;
      isDirty = true;
    }
    if (hasChanged(ry, lastRy)) {
      controllerData.ry = ry;
      isDirty = true;
    }
  }
  return isDirty;
}

bool ControllerHandler::processTriggers(ControllerPtr c) {

  int16_t l2 = c->brake();
  int16_t r2 = c->throttle();

  bool isDirty = false;

  if (l2 > L2_DEADZONE || r2 > R2_DEADZONE) {
    if (hasChanged(l2, lastL2)) {
      controllerData.l2 = l2;
      isDirty = true;
    }
    if (hasChanged(r2, lastR2)) {
      controllerData.r2 = r2;
      isDirty = true;
    }
  }
  return isDirty;
}

bool ControllerHandler::processButtons(ControllerPtr c) {

  uint16_t buttons = c->buttons();
  uint8_t dpad = c->dpad();
  uint16_t misc = c->miscButtons();

  bool isDirty = false;

  if (buttons != lastButtons) {
    controllerData.buttons = buttons;
    lastButtons = buttons;
    isDirty = true;
  }

  if (dpad != lastDpad) {
    controllerData.dpad = dpad;
    lastDpad = dpad;
    isDirty = true;
  }

  if (misc != lastMisc) {
    controllerData.misc = misc;
    lastMisc = misc;
    isDirty = true;
  }
  return isDirty;
}
