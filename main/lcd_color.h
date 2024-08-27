#pragma once

#include <cstdint>

typedef uint16_t LcdColor;

inline LcdColor lcdColor(uint8_t r, uint8_t g, uint8_t b) {
  const uint16_t rgb = static_cast<uint16_t>((r & 0b011111) << 11) |
                       static_cast<uint16_t>((g & 0b111111) << 5) |
                       static_cast<uint16_t>((b & 0b011111) << 0);
  return ((rgb & 0xFF) << 8) | ((rgb >> 8) & 0xFF);
}