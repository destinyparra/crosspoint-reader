#include <GfxRenderer.h>

#include "MappedInputManager.h"
#include "ReadingStatsActivity.h"
#include "components/UITheme.h"
#include "fontIds.h"

ReadingStatsActivity::ReadingStatsActivity(GfxRenderer& renderer,
                                           MappedInputManager& mappedInput)
    : Activity("ReadingStats", renderer, mappedInput) {}

void ReadingStatsActivity::onEnter() {
  Activity::onEnter();
  requestUpdate();
}

void ReadingStatsActivity::loop() {
  if (mappedInput.wasReleased(MappedInputManager::Button::Back)) {
    onGoHome();
  }
}

void ReadingStatsActivity::render(RenderLock&&) {
  const int pageWidth = renderer.getScreenWidth();
  const auto& metrics = UITheme::getInstance().getMetrics();

  renderer.clearScreen();

  GUI.drawHeader(renderer,
                 Rect{0, metrics.topPadding, pageWidth, metrics.homeTopPadding},
                 "Reading Stats");

  renderer.drawCenteredText(UI_10_FONT_ID, metrics.homeTopPadding + 80,
                            "Stats page works");

  renderer.displayBuffer();
}