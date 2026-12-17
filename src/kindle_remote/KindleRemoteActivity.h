#pragma once

#include <I18n.h>

#include "KindleClickProtocol.h"
#include "activities/Activity.h"

// Settings > Connectivity > Kindle Remote.
//
// While this screen is open the Xteink is a Bluetooth page-turn remote for a
// Kindle: the page buttons turn the Kindle's pages. Leaving the screen turns
// the remote off and hands Bluetooth back to CrossPoint.
class KindleRemoteActivity final : public Activity {
 public:
  explicit KindleRemoteActivity(GfxRenderer& renderer, MappedInputManager& mappedInput)
      : Activity("KindleRemote", renderer, mappedInput) {}

  void onEnter() override;
  void onExit() override;
  void loop() override;
  void render(RenderLock&&) override;
  bool preventAutoSleep() override;

 private:
  kindleremote::ButtonsThisPass readButtons() const;
  void run(kindleremote::Command command);

  // A one-line note under the status card, cleared when the link changes.
  // Points at a translated string, so it needs no storage of its own.
  const char* note = nullptr;
  kindleremote::Link shownLink = kindleremote::Link::RadioOff;
  bool startFailed = false;

  int drawStatusCard(int x, int y, int width) const;
  int drawParagraph(int fontId, const char* text, int x, int y, int width,
                    EpdFontFamily::Style style = EpdFontFamily::REGULAR) const;
};
