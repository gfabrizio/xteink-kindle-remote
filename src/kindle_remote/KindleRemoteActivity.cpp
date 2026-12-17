#include "KindleRemoteActivity.h"

#include <BlePageTurner.h>
#include <GfxRenderer.h>
#include <I18n.h>
#include <Logging.h>

#include <string>

#include "KindleRemote.h"
#include "MappedInputManager.h"
#include "components/UITheme.h"
#include "fontIds.h"

using kindleremote::Command;
using kindleremote::Link;
using Button = MappedInputManager::Button;

namespace {

// How long to wait for CrossPoint's own page turner to let go of the radio.
constexpr uint32_t kRadioHandoverMs = 2000;
constexpr int kCardPadding = 16;
constexpr int kCardBorder = 3;
constexpr int kParagraphGap = 10;
constexpr int kMaxParagraphLines = 6;

const char* keySetLabel(const kindleremote::KeySet set) {
  return set == kindleremote::KeySet::Arrows ? tr(STR_KINDLE_REMOTE_KEYS_ARROWS) : tr(STR_KINDLE_REMOTE_KEYS_PAGE);
}

}  // namespace

void KindleRemoteActivity::onEnter() {
  Activity::onEnter();
  note = nullptr;

  // CrossPoint's Bluetooth page turner normally stops when a book closes, but
  // make sure the radio is free (not up, starting or stopping) before this
  // screen takes it.
  const auto turner = bleturner::status();
  const bool turnerBusy = turner.running || turner.starting || turner.stopping;
  const bool radioFree = !turnerBusy || bleturner::stopNow(kRadioHandoverMs);
  startFailed = !radioFree || !kindleremote::start();
  if (startFailed) LOG_ERR("KINDLE", "remote did not start (radio free: %d)", radioFree);

  shownLink = kindleremote::link();
  requestUpdate();
}

void KindleRemoteActivity::onExit() {
  kindleremote::stop();
  Activity::onExit();
}

bool KindleRemoteActivity::preventAutoSleep() { return kindleremote::keepAwake(kindleremote::link()); }

kindleremote::ButtonsThisPass KindleRemoteActivity::readButtons() const {
  kindleremote::ButtonsThisPass b;
  b.nextPressed = mappedInput.wasPressed(Button::Right) || mappedInput.wasPressed(Button::Down) ||
                  mappedInput.wasPressed(Button::PageForward);
  b.previousPressed = mappedInput.wasPressed(Button::Left) || mappedInput.wasPressed(Button::Up) ||
                      mappedInput.wasPressed(Button::PageBack);
  b.backReleased = mappedInput.wasReleased(Button::Back);
  b.confirmReleased = mappedInput.wasReleased(Button::Confirm);
  if (b.confirmReleased) b.confirmHeldMs = mappedInput.getHeldTime();
  return b;
}

void KindleRemoteActivity::loop() {
  run(kindleremote::commandFor(readButtons()));

  // Redraw only when the link changes: a page turn must never wait for an
  // e-ink refresh.
  const Link now = kindleremote::link();
  if (now != shownLink) {
    shownLink = now;
    note = nullptr;
    requestUpdate();
  }
}

void KindleRemoteActivity::run(const Command command) {
  switch (command) {
    case Command::NextPage:
      kindleremote::turn(kindleremote::Turn::Next);
      return;
    case Command::PreviousPage:
      kindleremote::turn(kindleremote::Turn::Previous);
      return;
    case Command::Leave:
      finish();
      return;
    case Command::SwitchKeys:
      kindleremote::setKeySet(kindleremote::otherKeySet(kindleremote::keySet()));
      note = nullptr;
      requestUpdate();
      return;
    case Command::ForgetPairings:
      kindleremote::forgetPairings();
      note = tr(STR_KINDLE_REMOTE_FORGOTTEN);
      requestUpdate();
      return;
    case Command::None:
      return;
  }
}

int KindleRemoteActivity::drawParagraph(const int fontId, const char* text, const int x, const int y,
                                        const int width, const EpdFontFamily::Style style) const {
  int lineY = y;
  for (const auto& line : renderer.wrappedText(fontId, text, width, kMaxParagraphLines, style)) {
    renderer.drawText(fontId, x, lineY, line.c_str(), true, style);
    lineY += renderer.getLineHeight(fontId);
  }
  return lineY + kParagraphGap;
}

// A filled card while a reader is connected, an outlined one otherwise, so the
// state reads from across the room. Returns the y below the card.
int KindleRemoteActivity::drawStatusCard(const int x, const int y, const int width) const {
  const Link link = kindleremote::link();
  const bool connected = link == Link::Pairing || link == Link::Ready;

  const char* title = tr(STR_KINDLE_REMOTE_WAITING);
  std::string detail = std::string(tr(STR_KINDLE_REMOTE_VISIBLE_AS)) + " \"" + kindleremote::kDeviceName + "\"";
  switch (link) {
    case Link::RadioOff:
      title = tr(STR_KINDLE_REMOTE_RADIO_OFF);
      detail = tr(STR_KINDLE_REMOTE_RESTART_HINT);
      break;
    case Link::Waiting:
      break;
    case Link::Pairing:
      title = tr(STR_KINDLE_REMOTE_CONNECTED);
      detail = tr(STR_KINDLE_REMOTE_PAIRING);
      break;
    case Link::Ready:
      title = tr(STR_KINDLE_REMOTE_CONNECTED);
      detail = tr(STR_KINDLE_REMOTE_READY);
      break;
  }

  const int titleHeight = renderer.getLineHeight(UI_12_FONT_ID);
  const int detailHeight = renderer.getLineHeight(UI_10_FONT_ID);
  const int height = kCardPadding * 2 + titleHeight + detailHeight;
  if (connected) {
    renderer.fillRect(x, y, width, height);
  } else {
    renderer.drawRect(x, y, width, height, kCardBorder, true);
  }

  const bool black = !connected;
  const int textWidth = width - kCardPadding * 2;
  const std::string titleLine = renderer.truncatedText(UI_12_FONT_ID, title, textWidth, EpdFontFamily::BOLD);
  const std::string detailLine = renderer.truncatedText(UI_10_FONT_ID, detail.c_str(), textWidth);
  renderer.drawText(UI_12_FONT_ID, x + kCardPadding, y + kCardPadding, titleLine.c_str(), black, EpdFontFamily::BOLD);
  renderer.drawText(UI_10_FONT_ID, x + kCardPadding, y + kCardPadding + titleHeight, detailLine.c_str(), black);
  return y + height;
}

void KindleRemoteActivity::render(RenderLock&&) {
  const auto& metrics = UITheme::getInstance().getMetrics();
  const int pageWidth = renderer.getScreenWidth();
  const int x = metrics.contentSidePadding;
  const int width = pageWidth - metrics.contentSidePadding * 2;

  renderer.clearScreen();
  GUI.drawHeader(renderer, Rect{0, metrics.topPadding, pageWidth, metrics.headerHeight}, tr(STR_KINDLE_REMOTE));

  int y = metrics.topPadding + metrics.headerHeight + 20;
  y = drawStatusCard(x, y, width) + 24;

  if (note != nullptr) y = drawParagraph(UI_10_FONT_ID, note, x, y, width, EpdFontFamily::BOLD);

  if (kindleremote::link() == Link::Waiting) {
    y = drawParagraph(UI_10_FONT_ID, tr(STR_KINDLE_REMOTE_PAIR_TITLE), x, y, width, EpdFontFamily::BOLD);
    y = drawParagraph(UI_10_FONT_ID, tr(STR_KINDLE_REMOTE_PAIR_STEPS), x, y, width);
  }

  y = drawParagraph(UI_10_FONT_ID, tr(STR_KINDLE_REMOTE_BUTTONS_TITLE), x, y, width, EpdFontFamily::BOLD);
  y = drawParagraph(UI_10_FONT_ID, tr(STR_KINDLE_REMOTE_BUTTON_NEXT), x, y - kParagraphGap, width);
  y = drawParagraph(UI_10_FONT_ID, tr(STR_KINDLE_REMOTE_BUTTON_PREV), x, y - kParagraphGap, width);
  y = drawParagraph(UI_10_FONT_ID, tr(STR_KINDLE_REMOTE_BUTTON_KEYS), x, y - kParagraphGap, width);
  y = drawParagraph(UI_10_FONT_ID, tr(STR_KINDLE_REMOTE_BUTTON_FORGET), x, y - kParagraphGap, width);

  const std::string keys = std::string(tr(STR_KINDLE_REMOTE_KEYS_SENT)) + " " + keySetLabel(kindleremote::keySet());
  y = drawParagraph(SMALL_FONT_ID, keys.c_str(), x, y, width);
  drawParagraph(SMALL_FONT_ID, tr(STR_KINDLE_REMOTE_STAY_HERE), x, y, width);

  const auto labels =
      mappedInput.mapLabels(tr(STR_BACK), tr(STR_KINDLE_REMOTE_KEYS_HINT), tr(STR_PREV_PAGE), tr(STR_NEXT_PAGE));
  GUI.drawButtonHints(renderer, labels.btn1, labels.btn2, labels.btn3, labels.btn4);
  renderer.displayBuffer();
}
