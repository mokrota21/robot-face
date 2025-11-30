#ifndef DOODLE_DATA_H
#define DOODLE_DATA_H

#include <Arduino.h>

struct DoodlePixel {
  uint8_t x;
  uint8_t y;
  uint8_t r;
  uint8_t g;
  uint8_t b;
  int8_t dx;
  int8_t dy;
};

// Generated from test_face.png
const DoodlePixel faceData[] = {
  {0, 0, 255, 0, 0, 0, 1},\n  {1, 0, 0, 255, 0, 1, 1},\n  {0, 1, 0, 0, 255, 1, 0},\n  {1, 1, 255, 255, 255, 1, 0}
};

const int faceDataCount = sizeof(faceData) / sizeof(faceData[0]);

#endif
