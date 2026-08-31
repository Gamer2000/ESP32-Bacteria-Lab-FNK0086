#include "Display.h"

#include <math.h>

#include "Config.h"

namespace BacteriaLab {

bool Display::begin() {
  frame_.setColorDepth(16);
  frame_.setAttribute(PSRAM_ENABLE, true);
  return frame_.createSprite(Config::SCREEN_WIDTH, Config::SCREEN_HEIGHT) != nullptr;
}

void Display::drawButton(int16_t x, int16_t width, const char* label,
                         uint16_t color, bool active) {
  const int16_t y = Config::CONTROLS_TOP + 4;
  const uint16_t fill = active ? color : 0x18E3;
  frame_.fillRoundRect(x, y, width, 30, 4, fill);
  frame_.drawRoundRect(x, y, width, 30, 4, color);
  frame_.setTextDatum(MC_DATUM);
  frame_.setTextColor(TFT_WHITE, fill);
  frame_.drawString(label, x + width / 2, y + 15, 2);
}

void Display::render(const World& world, bool running, bool recording,
                     uint32_t recordingSeconds) {
  constexpr uint16_t BACKGROUND = 0x0841;
  constexpr uint16_t HUD = 0x10A2;
  constexpr uint16_t CONTROLS = 0x0841;
  constexpr uint16_t FOOD = 0xF800;          // visually yellow: C02
  // Raw RGB565 values calibrated from the photographed COLOR TEST 01.
  constexpr uint16_t DEATH_ENERGY = 0xFFFF;  // visually black: C01
  constexpr uint16_t DEATH_AGE = 0x7BEF;     // visually gray: C10
  constexpr uint16_t DEATH_KIA = 0xFDA0;     // visually orange: C08
  constexpr uint16_t TOXIN = 0x001F;         // visually cyan: C04
  constexpr uint16_t DEATH_TOXIN = 0x7BE0;   // visually pink: C13
  // One color for every living bacterium. Species remain available in Serial.
  // Calibrated on the Freenove display: TFT_GREEN appears violet here.
  // The same raw value is visibly green on the PAUSE button outline.
  constexpr uint16_t LIVING_BACTERIUM = 0xF81F;

  frame_.fillSprite(BACKGROUND);
  frame_.fillRect(0, 0, Config::SCREEN_WIDTH, Config::HUD_HEIGHT, HUD);
  frame_.fillRect(0, Config::CONTROLS_TOP, Config::SCREEN_WIDTH, Config::CONTROLS_HEIGHT, CONTROLS);

  const FoodSource* food = world.food();
    for (uint16_t i = 0; i < Config::FOOD_SOURCES; ++i) {
      if (!food[i].active) continue;
      frame_.fillCircle(static_cast<int16_t>(food[i].x),
                        Config::HUD_HEIGHT + static_cast<int16_t>(food[i].y),
                        6, FOOD);
    }

    const ToxinSource* toxins = world.toxins();
    for (uint8_t i = 0; i < Config::TOXIN_SOURCES; ++i) {
      if (!toxins[i].active) continue;
      frame_.fillCircle(static_cast<int16_t>(toxins[i].x),
                        Config::HUD_HEIGHT + static_cast<int16_t>(toxins[i].y),
                        6, TOXIN);
    }

    const Biomass* biomass = world.biomass();
    for (uint16_t i = 0; i < Config::MAX_BIOMASS; ++i) {
      if (!biomass[i].active) continue;
      uint16_t deathColor = DEATH_ENERGY;
      if (biomass[i].cause == DeathCause::Age) deathColor = DEATH_AGE;
      else if (biomass[i].cause == DeathCause::KIA) deathColor = DEATH_KIA;
      else if (biomass[i].cause == DeathCause::Toxin) deathColor = DEATH_TOXIN;
      frame_.fillCircle(static_cast<int16_t>(biomass[i].x),
                        Config::HUD_HEIGHT + static_cast<int16_t>(biomass[i].y),
                        biomass[i].radius, deathColor);
      frame_.drawPixel(static_cast<int16_t>(biomass[i].x),
                       Config::HUD_HEIGHT + static_cast<int16_t>(biomass[i].y),
                       TFT_WHITE);
    }

    const Bacterium* bacteria = world.bacteria();
    for (uint16_t i = 0; i < Config::MAX_BACTERIA; ++i) {
      if (!bacteria[i].alive) continue;
      const int16_t x = static_cast<int16_t>(bacteria[i].x);
      const int16_t y = Config::HUD_HEIGHT + static_cast<int16_t>(bacteria[i].y);
      frame_.fillCircle(x, y, Config::bacteriumRadius(bacteria[i].energy),
                        LIVING_BACTERIUM);
    }
  const Statistics& s = world.stats();
  frame_.setTextColor(TFT_WHITE, HUD);
  frame_.setTextDatum(TL_DATUM);
  frame_.drawString("v0.14.8", 4, 3, 2);
  frame_.setTextDatum(TR_DATUM);
  String status = "L" + String(s.alive);
  if (recording) {
    const uint32_t minutes = recordingSeconds / 60;
    const uint8_t seconds = recordingSeconds % 60;
    status += " REC ";
    if (minutes < 10) status += '0';
    status += String(minutes);
    status += ':';
    if (seconds < 10) status += '0';
    status += String(seconds);
  }
  frame_.drawString(status, Config::SCREEN_WIDTH - 4, 3, 2);

  drawButton(3, 74, running ? "PAUSE" : "RUN", 0xF81F, !running);
  drawButton(83, 74, "RESET", 0xFDA0, false);
  drawButton(163, 74, recording ? "STOP" : "REC",
             recording ? 0xFDA0 : 0xF81F, recording);
  frame_.pushSprite(0, 0);
}

}  // namespace BacteriaLab
