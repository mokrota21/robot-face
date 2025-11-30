#include <SPI.h>
#include "hand_doodle.h"

// Pin definitions
#define TFT_CS   10
#define TFT_DC    6
#define TFT_RST  8

// Display resolution
#define TFT_WIDTH  128
#define TFT_HEIGHT 128

// Helper: convert 8-bit RGB to 16-bit RGB565
uint16_t color565(uint8_t r, uint8_t g, uint8_t b) {
  // return ((b >> 3) | (r & 0xF8) << 8) | ((g & 0xFC) << 3);
  return ((b & 0xF8) << 8) | ((g & 0xFC) << 3) | (r >> 3);
}

// Send a command byte
void tftCommand(uint8_t cmd) {
  digitalWrite(TFT_DC, LOW);
  digitalWrite(TFT_CS, LOW);
  SPI.transfer(cmd);
  digitalWrite(TFT_CS, HIGH);
}

// Send a data byte
void tftData(uint8_t data) {
  digitalWrite(TFT_DC, HIGH);
  digitalWrite(TFT_CS, LOW);
  SPI.transfer(data);
  digitalWrite(TFT_CS, HIGH);
}

// Set drawing area
void setAddrWindow(uint8_t x0, uint8_t y0, uint8_t x1, uint8_t y1) {
  tftCommand(0x2A); // Column address set
  tftData(0x00); tftData(x0);
  tftData(0x00); tftData(x1);

  tftCommand(0x2B); // Row address set
  tftData(0x00); tftData(y0);
  tftData(0x00); tftData(y1);

  tftCommand(0x2C); // Memory write
}

// Draw one pixel in RGB565
void drawPixel(uint8_t x, uint8_t y, uint16_t color) {
  setAddrWindow(x, y, x, y);
  tftData(color >> 8);    // high byte
  tftData(color & 0xFF);  // low byte
}

// Basic initialization sequence for ILI9163C
void initTFT() {
  digitalWrite(TFT_RST, LOW);
  delay(50);
  digitalWrite(TFT_RST, HIGH);
  delay(50);

  tftCommand(0x11); // Sleep out
  delay(120);
  tftCommand(0x3A); // Interface pixel format
  tftData(0x05);    // 16-bit color
  tftCommand(0x29); // Display on
}

void smiling_face() {
  setAddrWindow(0, 0, TFT_WIDTH - 1, TFT_HEIGHT - 1);
  
}

// Animation engine
void display(const DoodlePixel* pixels, int count, int speed) {
  // Cycle 1: Original positions
  for (int i = 0; i < count; i++) {
    // Erase position from Cycle 2
    drawPixel(pixels[i].x + pixels[i].dx, pixels[i].y + pixels[i].dy, 0); 
    // Draw position from Cycle 1
    drawPixel(pixels[i].x, pixels[i].y, color565(pixels[i].r, pixels[i].g, pixels[i].b));
  }
  delay(speed);

  // Cycle 2: Animated positions
  for (int i = 0; i < count; i++) {
    // Erase position from Cycle 1
    drawPixel(pixels[i].x, pixels[i].y, 0);
    // Draw position from Cycle 2
    drawPixel(pixels[i].x + pixels[i].dx, pixels[i].y + pixels[i].dy, color565(pixels[i].r, pixels[i].g, pixels[i].b));
  }
  delay(speed);
}

void setup() {
  pinMode(TFT_CS, OUTPUT);
  pinMode(TFT_DC, OUTPUT);
  pinMode(TFT_RST, OUTPUT);

  SPI.begin();
  SPI.beginTransaction(SPISettings(8000000, MSBFIRST, SPI_MODE0));

  initTFT();
  
  // Clear screen to black once
  setAddrWindow(0, 0, TFT_WIDTH - 1, TFT_HEIGHT - 1);
  for (uint16_t i = 0; i < TFT_WIDTH * TFT_HEIGHT; i++) {
    tftData(0); tftData(0);
  }
}

void loop() {
  display(faceData, faceDataCount, 100); // Animate with 200ms delay
}
