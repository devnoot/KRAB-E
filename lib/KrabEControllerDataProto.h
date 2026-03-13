#pragma once
#include <Arduino.h>

struct KrabEControllerData {
  int16_t lx;
  int16_t ly;
  int16_t rx;
  int16_t ry;
  uint8_t l2;
  uint8_t r2;
  uint16_t buttons;
  uint8_t dpad;
  uint16_t misc;  // start and select are considered misc buttons
} __attribute__((packed));
