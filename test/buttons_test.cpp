// The Kindle Remote screen: buttons, connection state, auto-sleep.

#include <gtest/gtest.h>

#include "KindleClickProtocol.h"

using namespace kindleremote;

namespace {

ButtonsThisPass confirmHeldFor(const uint32_t ms) {
  ButtonsThisPass b;
  b.confirmReleased = true;
  b.confirmHeldMs = ms;
  return b;
}

}  // namespace

TEST(Buttons, NothingPressedDoesNothing) { EXPECT_EQ(commandFor({}), Command::None); }

TEST(Buttons, NextAndPreviousTurnPages) {
  ButtonsThisPass next;
  next.nextPressed = true;
  EXPECT_EQ(commandFor(next), Command::NextPage);

  ButtonsThisPass previous;
  previous.previousPressed = true;
  EXPECT_EQ(commandFor(previous), Command::PreviousPage);
}

TEST(Buttons, BackLeavesTheScreen) {
  ButtonsThisPass b;
  b.backReleased = true;
  EXPECT_EQ(commandFor(b), Command::Leave);
}

TEST(Buttons, AShortConfirmSwitchesTheKeys) {
  EXPECT_EQ(commandFor(confirmHeldFor(0)), Command::SwitchKeys);
  EXPECT_EQ(commandFor(confirmHeldFor(kForgetHoldMs - 1)), Command::SwitchKeys);
}

TEST(Buttons, HoldingConfirmThreeSecondsForgetsThePairing) {
  EXPECT_EQ(kForgetHoldMs, 3000u);
  EXPECT_EQ(commandFor(confirmHeldFor(kForgetHoldMs)), Command::ForgetPairings);
  EXPECT_EQ(commandFor(confirmHeldFor(60000)), Command::ForgetPairings);
}

TEST(Buttons, APageTurnWinsOverEverythingElseInTheSamePass) {
  ButtonsThisPass b = confirmHeldFor(kForgetHoldMs);
  b.backReleased = true;
  b.nextPressed = true;
  EXPECT_EQ(commandFor(b), Command::NextPage);

  b.nextPressed = false;
  b.previousPressed = true;
  EXPECT_EQ(commandFor(b), Command::PreviousPage);
}

TEST(Buttons, BackWinsOverConfirm) {
  ButtonsThisPass b = confirmHeldFor(kForgetHoldMs);
  b.backReleased = true;
  EXPECT_EQ(commandFor(b), Command::Leave);
}

TEST(Buttons, HoldTimeWithoutAReleaseIsIgnored) {
  ButtonsThisPass b;
  b.confirmHeldMs = kForgetHoldMs;
  EXPECT_EQ(commandFor(b), Command::None);
}

TEST(LinkState, RadioOffWinsOverAnyStaleConnectionFlags) {
  EXPECT_EQ(linkFor(false, false, false), Link::RadioOff);
  EXPECT_EQ(linkFor(false, true, true), Link::RadioOff);
}

TEST(LinkState, FollowsConnectionThenEncryption) {
  EXPECT_EQ(linkFor(true, false, false), Link::Waiting);
  EXPECT_EQ(linkFor(true, true, false), Link::Pairing);
  EXPECT_EQ(linkFor(true, true, true), Link::Ready);
}

TEST(LinkState, EncryptionWithoutAConnectionIsJustWaiting) { EXPECT_EQ(linkFor(true, false, true), Link::Waiting); }

TEST(AutoSleep, StaysAwakeOnlyWhileAReaderIsConnected) {
  EXPECT_FALSE(keepAwake(Link::RadioOff));
  EXPECT_FALSE(keepAwake(Link::Waiting));
  EXPECT_TRUE(keepAwake(Link::Pairing));
  EXPECT_TRUE(keepAwake(Link::Ready));
}
