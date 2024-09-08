#pragma once

#include <cstdint>

#include <esp_lcd_touch.h>

typedef enum {
  TouchPointEmpty,
  TouchPointEdgeBar,
  TouchPointLcd,
} TouchPointEvent;

struct TouchPoint {
  const TouchPointEvent event;

  const uint16_t x;

  const uint16_t y;

  TouchPoint(TouchPointEvent event, uint16_t x, uint16_t y)
      : event(event), x(x), y(y) {}
};

class TouchPanel {
 private:
  const esp_lcd_touch_handle_t touchPanel;

  const uint16_t panelWidth;
  const uint16_t panelHeight;
  bool swappedXY;

  TouchPanel(esp_lcd_touch_handle_t touchPanel,
             uint16_t width,
             uint16_t height,
             bool swappedXY)
      : touchPanel(touchPanel),
        panelWidth(width),
        panelHeight(height),
        swappedXY(swappedXY) {}

 public:
  static TouchPanel init();

  uint16_t getPanelWidth() {
    if (swappedXY) {
      return panelHeight;
    } else {
      return panelWidth;
    }
  }

  uint16_t getPanelHeight() {
    if (swappedXY) {
      return panelWidth;
    } else {
      return panelHeight;
    }
  }

  TouchPoint readPoint();

  void readAndPrintPoint();
};
