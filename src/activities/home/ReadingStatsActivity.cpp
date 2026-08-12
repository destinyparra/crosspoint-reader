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
      // save curr line built
      if (!currentLine.empty()) {
        titleLines.push_back(currentLine);
        currentLine.clear();
      }

      // check whether this word fits by itself
      const int wordWidth = renderer.getTextWidth(UI_10_FONT_ID, word.c_str());

      if (wordWidth <= availableWidth) {
        currentLine = word;
      } else {
        std::string chunk;

        for (char c : word) {
          std::string testChunk = chunk + c;

          const int chunkWidth =
              renderer.getTextWidth(UI_10_FONT_ID, testChunk.c_str());

          if (chunkWidth <= availableWidth) {
            chunk = testChunk;
          } else {
            if (!chunk.empty()) {
              titleLines.push_back(chunk);
            }
            chunk = std::string(1, c);
          }
        }
        currentLine = chunk;
      }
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

  // drawing the text inside the circle
  for (const std::string& line : titleLines) {
    renderer.drawCenteredText(UI_10_FONT_ID, titleY, line.c_str());
    titleY += lineHeight + 4;
  }
  const int circleCenterX = pageWidth / 2;  // puts horizontally in the middle
  const int circleCenterY =
      titleY + 60;  // places 60 pixels below the end of wrapped title
  const int circleRadius = 45;    // controls the size
  const int circleLineWidth = 3;  // controls the thickness

  renderer.drawArc(circleRadius, circleCenterX, circleCenterY, 1, -1,
                   circleLineWidth, true);  // upper-right quarter
  renderer.drawArc(circleRadius, circleCenterX, circleCenterY, -1, -1,
                   circleLineWidth, true);  // upper-left quarter
  renderer.drawArc(circleRadius, circleCenterX, circleCenterY, -1, 1,
                   circleLineWidth, true);  // lower-right quarter
  renderer.drawArc(circleRadius, circleCenterX, circleCenterY, 1, 1,
                   circleLineWidth, true);  // lower-left quarter

  const char* progressText = "42%";

  renderer.drawCenteredText(UI_10_FONT_ID, circleCenterY + 5, progressText);
  //  using c_str because CP drawing func expects text in the older c-style
  //  string
  renderer.displayBuffer();
}

// drawArc
// drawArc(maxRadius, cx, cy, xDir, yDir, lineWidth, state)
// maxRadius → 45
// cx        → horizontal center
// cy        → vertical center
// xDir      → left (-1) or right (+1)
// yDir      → up (-1) or down (+1)
// lineWidth → 3
// state     → true means draw black pixels

//              yDir = -1

//              -1,-1 | +1,-1
//                     |
//              -------+-------
//                     |
//              -1,+1 | +1,+1

//              yDir = +1