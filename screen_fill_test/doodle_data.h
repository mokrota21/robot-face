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

// A simple smiling face
const DoodlePixel faceData[] = {
  // Left Eye
  {35, 40, 255, 255, 255, 1, 0},
  {36, 40, 255, 255, 255, 0, 1},
  {35, 41, 255, 255, 255, -1, 0},
  {36, 41, 255, 255, 255, 0, -1},
  
  // Right Eye
  {92, 40, 255, 255, 255, 1, 0},
  {93, 40, 255, 255, 255, 0, 1},
  {92, 41, 255, 255, 255, -1, 0},
  {93, 41, 255, 255, 255, 0, -1},

  // Mouth (Simple curve)
  {35, 80, 255, 200, 0, 0, 1},
  {40, 85, 255, 200, 0, 1, 0},
  {45, 88, 255, 200, 0, 0, -1},
  {50, 90, 255, 200, 0, -1, 0},
  {55, 91, 255, 200, 0, 0, 1},
  {60, 92, 255, 200, 0, 1, 0}, // Center bottom
  {65, 92, 255, 200, 0, 0, -1},
  {70, 91, 255, 200, 0, -1, 0},
  {75, 90, 255, 200, 0, 0, 1},
  {80, 88, 255, 200, 0, 1, 0},
  {85, 85, 255, 200, 0, 0, -1},
  {90, 80, 255, 200, 0, -1, 0}
};

const int faceDataCount = sizeof(faceData) / sizeof(faceData[0]);

#endif
