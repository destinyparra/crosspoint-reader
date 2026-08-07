#include "ReadingStatsActivity.h"

#include <GfxRenderer.h>

#include "MappedInputManager.h"
#include "RecentBooksStore.h"  // crosspoints built-in recent
#include "components/UITheme.h"
#include "fontIds.h"

ReadingStatsActivity::ReadingStatsActivity(GfxRenderer& renderer,
                                           MappedInputManager& mappedInput)
    : Activity("ReadingStats", renderer, mappedInput) {}

void ReadingStatsActivity::onEnter() {
  Activity::onEnter();
  // Start getting the books (using line from HomeActivity.cpp)
  const auto& books = RECENT_BOOKS.getBooks();
  if (!books.empty()) {
    currentBookTitle = books[0].title;
  } else {
    // fallback if there arent any books
    currentBookTitle = "No recent book";
  }
  const auto requestUpdate();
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
                            currentBookTitle.c_str());
  //  using c_str because CP drawing func expects text in the older c-style
  //  string
  renderer.displayBuffer();
}