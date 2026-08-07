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

  //  defining own padding
  const int titleWidth =
      renderer.getTextWidth(UI_10_FONT_ID, currentBookTitle.c_str());
  const int sidePadding = 20;
  const int availableWidth = pageWidth - (sidePadding * 2);

  if (titleWidth <= availableWidth) {
    renderer.drawCenteredText(UI_10_FONT_ID, metrics.homeTopPadding + 80,
                              currentBookTitle.c_str());
  } else {
    size_t middle = currentBookTitle.length() / 2;
    // find space before midpoint
    size_t splitPosition = currentBookTitle.rfind(' ', middle);

    // start at char 0 and take everything until splitpOstion
    if (splitPosition != std::string::npos) {
      std::string firstLine = currentBookTitle.substr(0, splitPosition);
      std::string secondLine = currentBookTitle.substr(
          splitPosition +
          1);  // the +1 prevents the second line from starting with a space
    }
  }

  //  using c_str because CP drawing func expects text in the older c-style
  //  string
  renderer.displayBuffer();
}