#include "ReadingStatsActivity.h"

#include <GfxRenderer.h>

#include <sstream>
#include <vector>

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

  // //  defining own padding
  // const int titleWidth =
  //     renderer.getTextWidth(UI_10_FONT_ID, currentBookTitle.c_str());
  const int sidePadding = 20;
  const int availableWidth = pageWidth - (sidePadding * 2);

  std::vector<std::string> titleLines;

  // break the title into individual words

  std::istringstream titleStream(
      currentBookTitle);  // reads the title one word at a time

  std::string word;         // the word currently considering
  std::string currentLine;  // the line currently building

  // loop thru every word. >> operator automatically separates them at
  // whitespace
  while (titleStream >> word) {
    std::string testLine;

    if (currentLine.empty()) {
      testLine = word;
    } else {
      testLine = currentLine + " " + word;
    }
    const int testWidth =
        renderer.getTextWidth(UI_10_FONT_ID, testLine.c_str());

    if (testWidth <= availableWidth) {
      currentLine = testLine;
    } else {
      titleLines.push_back(currentLine);
      currentLine = word;
    }
  }
  // When the while loop finishes, currentLine still contains the lastline

  if (!currentLine.empty()) {
    titleLines.push_back(currentLine);
  }

  // Find height of one line
  const int lineHeight = renderer.getLineHeight(
      UI_10_FONT_ID);  // asks renderer how many vertical pixels one line of the
                       // font occupies

  // define where title begins
  int titleY =
      metrics.homeTopPadding +
      80;  // titleY is not const bcuz its gonna change after drawing each line

  // loop thru wrapped lines. The & means refrencing the existingstring rather
  // than making a new copy of it
  for (const std::string& line : titleLines) {
    renderer.drawCenteredText(UI_10_FONT_ID, titleY, line.c_str());

    // need to move down after each line or it would draw each line on the same
    // y coordinate
    titleY += lineHeight + 4;  // replace w a crosspoint theme spacing value
  }

  //  using c_str because CP drawing func expects text in the older c-style
  //  string
  renderer.displayBuffer();
}