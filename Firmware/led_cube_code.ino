/*
 * SM2 Builds - 6x6x6 LED Cube
 * SPDX-License-Identifier: MIT
 *
 * Original example firmware for the SM2 Arduino Uno R3 PCB.
 *
 * Coordinates: x = column within a row (1..6 on the PCB),
 * y = row (R1..R6), z = layer (L1..L6), all zero-based here.
 * Six anode registers (U2..U7) and one cathode register (U1).
 * Only one cathode layer is enabled at any time.
 */
#include <Arduino.h>

constexpr uint8_t SIZE = 6;
constexpr uint8_t DATA_PIN = 4;
constexpr uint8_t LATCH_PIN = 5;
constexpr uint8_t CLOCK_PIN = 6;
constexpr uint8_t LAYER_MASK = 0xFC;
constexpr uint16_t LAYER_US = 900;

// One byte per row and layer; bits 0..5 represent x coordinates.
uint8_t pixels[SIZE][SIZE] = {};
uint8_t nextLayer = 0;

void eraseFrame() {
  memset(pixels, 0, sizeof(pixels));
}

void voxel(int x, int y, int z, bool on = true) {
  if (x < 0 || x >= SIZE || y < 0 || y >= SIZE || z < 0 || z >= SIZE)
    return;
  const uint8_t bit = uint8_t(1U << x);
  if (on)
    pixels[z][y] |= bit;
  else
    pixels[z][y] &= uint8_t(~bit);
}

// The farthest register (U7) receives its byte first.
// U1 controls the six common cathodes; HIGH means disabled.
void sendFrame(uint8_t layer, bool enabled) {
  digitalWrite(LATCH_PIN, LOW);
  for (int8_t row = SIZE - 1; row >= 0; --row) {
    uint8_t data = enabled ? uint8_t(pixels[layer][row] << 2) : 0;
    shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, data);
  }
  uint8_t cathodes = LAYER_MASK;
  if (enabled)
    cathodes &= uint8_t(~(1U << (layer + 2)));
  shiftOut(DATA_PIN, CLOCK_PIN, MSBFIRST, cathodes);
  digitalWrite(LATCH_PIN, HIGH);
}

// Blank the previous layer before selecting the next one.
// Never stop refreshing while an animation frame is on screen.
void refreshLayer() {
  sendFrame(nextLayer, false);
  sendFrame(nextLayer, true);
  delayMicroseconds(LAYER_US);
  nextLayer = (nextLayer + 1) % SIZE;
}

void displayFor(uint16_t durationMs) {
  const unsigned long start = millis();
  do {
    refreshLayer();
  } while (millis() - start < durationMs);
  sendFrame(nextLayer, false);
}

void plane(uint8_t axis, uint8_t position) {
  eraseFrame();
  for (uint8_t a = 0; a < SIZE; ++a)
    for (uint8_t b = 0; b < SIZE; ++b) {
      if (axis == 0) voxel(position, a, b);
      if (axis == 1) voxel(a, position, b);
      if (axis == 2) voxel(a, b, position);
    }
}

void planeSweep() {
  for (uint8_t axis = 0; axis < 3; ++axis) {
    for (uint8_t p = 0; p < SIZE; ++p) {
      plane(axis, p);
      displayFor(85);
    }
    for (int8_t p = SIZE - 2; p >= 0; --p) {
      plane(axis, p);
      displayFor(85);
    }
  }
}

void boxOutline(uint8_t inset) {
  eraseFrame();
  const uint8_t last = SIZE - 1 - inset;
  for (uint8_t z = inset; z <= last; ++z)
    for (uint8_t y = inset; y <= last; ++y)
      for (uint8_t x = inset; x <= last; ++x) {
        // A wireframe edge lies on at least two boundary faces.
        uint8_t faces = (x == inset || x == last)
                      + (y == inset || y == last)
                      + (z == inset || z == last);
        if (faces >= 2) voxel(x, y, z);
      }
}

void breathingCube() {
  for (uint8_t repeat = 0; repeat < 3; ++repeat) {
    for (int8_t inset = 2; inset >= 0; --inset) {
      boxOutline(inset);
      displayFor(130);
    }
    for (uint8_t inset = 1; inset <= 2; ++inset) {
      boxOutline(inset);
      displayFor(130);
    }
  }
}

void diagonalWave() {
  // A luminous plane travels along the cube's main diagonal.
  const int lastSum = 3 * (SIZE - 1);
  for (uint8_t repeat = 0; repeat < 2; ++repeat) {
    for (int phase = 0; phase <= 2 * lastSum; ++phase) {
      const int position = phase <= lastSum ? phase : 2 * lastSum - phase;
      eraseFrame();
      for (uint8_t z = 0; z < SIZE; ++z)
        for (uint8_t y = 0; y < SIZE; ++y)
          for (uint8_t x = 0; x < SIZE; ++x)
            if (x + y + z == position) voxel(x, y, z);
      displayFor(70);
    }
  }
}

void perimeterPoint(uint8_t step, uint8_t &x, uint8_t &y) {
  const uint8_t edge = SIZE - 1;
  step %= 4 * edge;
  if (step < edge) {
    x = step; y = 0;
  } else if (step < 2 * edge) {
    x = edge; y = step - edge;
  } else if (step < 3 * edge) {
    x = 3 * edge - step; y = edge;
  } else {
    x = 0; y = 4 * edge - step;
  }
}

void rotatingHelix() {
  for (uint8_t phase = 0; phase < 60; ++phase) {
    eraseFrame();
    for (uint8_t z = 0; z < SIZE; ++z) {
      uint8_t x, y;
      perimeterPoint(phase + 3 * z, x, y);
      voxel(x, y, z);
      perimeterPoint(phase + 3 * z + 10, x, y);
      voxel(x, y, z);
    }
    displayFor(65);
  }
}

void fallingStars() {
  // Shift all existing points down, then spawn new points at the top.
  eraseFrame();
  for (uint8_t frame = 0; frame < 50; ++frame) {
    for (uint8_t z = 0; z < SIZE - 1; ++z)
      memcpy(pixels[z], pixels[z + 1], SIZE);
    memset(pixels[SIZE - 1], 0, SIZE);
    if (frame < 44) {
      for (uint8_t i = 0; i < 2; ++i)
        voxel(random(SIZE), random(SIZE), SIZE - 1);
    }
    displayFor(100);
  }
}

void pulse() {
  for (uint8_t repetition = 0; repetition < 3; ++repetition) {
    for (uint8_t z = 0; z < SIZE; ++z)
      for (uint8_t y = 0; y < SIZE; ++y)
        pixels[z][y] = 0x3F;
    displayFor(120);
    eraseFrame();
    displayFor(160);
  }
}

void setup() {
  digitalWrite(DATA_PIN, LOW);
  digitalWrite(CLOCK_PIN, LOW);
  digitalWrite(LATCH_PIN, HIGH);
  pinMode(DATA_PIN, OUTPUT);
  pinMode(CLOCK_PIN, OUTPUT);
  pinMode(LATCH_PIN, OUTPUT);
  eraseFrame();
  sendFrame(0, false);
}

void loop() {
  planeSweep();
  breathingCube();
  diagonalWave();
  rotatingHelix();
  fallingStars();
  pulse();
  eraseFrame();
  displayFor(400);
}
