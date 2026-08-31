#include "Controls.h"

#include "Config.h"

namespace BacteriaLab {

namespace {
constexpr int8_t TOUCH_SDA = 2;
constexpr int8_t TOUCH_SCL = 1;
constexpr int8_t TOUCH_RESET = -1;
constexpr int8_t TOUCH_INTERRUPT = -1;
}

Controls::Controls()
    : touch_(TOUCH_SDA, TOUCH_SCL, TOUCH_RESET, TOUCH_INTERRUPT) {}

void Controls::begin() {
  touch_.begin();
}

ControlEvent Controls::poll() {
  const FT6336U_TouchPointType points = touch_.scan();
  if (points.touch_count == 0) {
    touchHeld_ = false;
    return {};
  }
  if (touchHeld_) return {};
  touchHeld_ = true;

  const int16_t x = points.tp[0].x;
  const int16_t y = points.tp[0].y;
  if (x < 0 || x >= Config::SCREEN_WIDTH || y < 0 || y >= Config::SCREEN_HEIGHT) return {};

  if (y >= Config::CONTROLS_TOP) {
    if (x >= 3 && x <= 77) return {ControlAction::ToggleRun, x, y};
    if (x >= 83 && x <= 157) return {ControlAction::Reset, x, y};
    if (x >= 163 && x <= 237) {
      return {ControlAction::ToggleUniverseRecording, x, y};
    }
    return {};
  }
  return {};
}

}  // namespace BacteriaLab
