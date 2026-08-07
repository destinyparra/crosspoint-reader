#pragma once
#include <string>

#include "activities/Activity.h"

// Create a new screen based on crosspoint existing Activity class
class ReadingStatsActivity final : public Activity {
 public:
  ReadingStatsActivity(GfxRenderer& renderer, MappedInputManager& mappedInput);

  void onEnter() override;
  void loop() override;
  void render(RenderLock&&) override;

 private:
  std::string currentBookTitle;
};