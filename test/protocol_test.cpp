// What the Kindle sees: identity, advertisement and key reports.

#include <gtest/gtest.h>

#include <array>
#include <cstring>

#include "KindleClickProtocol.h"

using namespace kindleremote;

// These bytes paired with and turned pages on a Kindle Colorsoft (software
// 5.20.x). A change here can make the Kindle stop listing the remote, so it
// has to be deliberate.
TEST(KindleIdentity, PnpIdMatchesTheBytesProvenOnAKindle) {
  constexpr std::array<uint8_t, 7> proven = {0x01, 0x71, 0x01, 0x43, 0x04, 0x00, 0x01};
  EXPECT_EQ(pnpId(), proven);
}

TEST(KindleIdentity, ManufacturerDataMatchesTheBytesProvenOnAKindle) {
  constexpr std::array<uint8_t, 4> proven = {0x71, 0x01, 0x04, 0x43};
  EXPECT_EQ(manufacturerData(), proven);
}

TEST(KindleIdentity, ReportMapMatchesTheMapProvenOnAKindle) {
  constexpr uint8_t proven[] = {
      0x05, 0x01, 0x09, 0x06, 0xA1, 0x01, 0x85, 0x01, 0x05, 0x07, 0x19, 0xE0, 0x29, 0xE7, 0x15,
      0x00, 0x25, 0x01, 0x75, 0x01, 0x95, 0x08, 0x81, 0x02, 0x95, 0x01, 0x75, 0x08, 0x81, 0x01,
      0x95, 0x06, 0x75, 0x08, 0x15, 0x00, 0x25, 0x65, 0x05, 0x07, 0x19, 0x00, 0x29, 0x65, 0x81,
      0x00, 0x05, 0x0C, 0x95, 0x01, 0x75, 0x10, 0x15, 0x00, 0x26, 0xFF, 0x03, 0x19, 0x00, 0x2A,
      0xFF, 0x03, 0x81, 0x00, 0xC0,
  };
  ASSERT_EQ(sizeof(kReportMap), sizeof(proven));
  EXPECT_EQ(std::memcmp(kReportMap, proven, sizeof(proven)), 0);
}

TEST(KindleIdentity, PnpIdCarriesAmazonAndKindleClickLittleEndian) {
  const auto pnp = pnpId();
  EXPECT_EQ(pnp[0], kVendorIdSourceBluetoothSig);
  EXPECT_EQ(pnp[1] | (pnp[2] << 8), kAmazonCompanyId);
  EXPECT_EQ(pnp[3] | (pnp[4] << 8), kKindleClickProductId);
  EXPECT_EQ(pnp[5] | (pnp[6] << 8), kProductVersion);
}

TEST(KindleIdentity, ManufacturerDataIsCompanyLittleEndianThenProductBigEndian) {
  const auto mfg = manufacturerData();
  EXPECT_EQ(mfg[0] | (mfg[1] << 8), kAmazonCompanyId);
  EXPECT_EQ((mfg[2] << 8) | mfg[3], kKindleClickProductId);
}

TEST(Advertisement, FitsInOneLegacyAdvertisingPacket) {
  // flags 3 + HID service 4 + manufacturer data 6 + "Xteink Remote" 15
  EXPECT_EQ(advertisementSize(), 28u);
  EXPECT_LE(advertisementSize(), kMaxAdvertisementBytes);
}

TEST(Advertisement, NameIsWhatTheReadmeTellsPeopleToLookFor) { EXPECT_STREQ(kDeviceName, "Xteink Remote"); }

TEST(KeyReports, KeyDownPutsTheKeyInTheFirstSlotOnly) {
  const Report r = keyDownReport(kKeyPageDown);
  for (size_t i = 0; i < r.size(); i++) {
    EXPECT_EQ(r[i], i == kFirstKeySlot ? kKeyPageDown : 0) << "byte " << i;
  }
}

TEST(KeyReports, KeysUpIsAllZero) {
  for (const uint8_t byte : keysUpReport()) EXPECT_EQ(byte, 0);
}

TEST(KeyReports, NoModifierIsEverHeld) {
  // A modifier would turn Page Down into Shift+Page Down, which a Kindle ignores.
  EXPECT_EQ(keyDownReport(kKeyPageUp)[0], 0);
  EXPECT_EQ(keyDownReport(kKeyLeftArrow)[0], 0);
}

TEST(KeySets, PageKeysAreWhatAKindleTurnsPagesOn) {
  EXPECT_EQ(keyFor(KeySet::PageKeys, Turn::Next), 0x4E);      // Page Down
  EXPECT_EQ(keyFor(KeySet::PageKeys, Turn::Previous), 0x4B);  // Page Up
}

TEST(KeySets, ArrowsAreRightAndLeft) {
  EXPECT_EQ(keyFor(KeySet::Arrows, Turn::Next), 0x4F);      // Right Arrow
  EXPECT_EQ(keyFor(KeySet::Arrows, Turn::Previous), 0x50);  // Left Arrow
}

TEST(KeySets, SwitchingTwiceComesBack) {
  EXPECT_EQ(otherKeySet(KeySet::PageKeys), KeySet::Arrows);
  EXPECT_EQ(otherKeySet(KeySet::Arrows), KeySet::PageKeys);
  EXPECT_EQ(otherKeySet(otherKeySet(KeySet::PageKeys)), KeySet::PageKeys);
}

TEST(KeySets, StoredValuesRoundTrip) {
  EXPECT_EQ(keySetFromStored(static_cast<uint8_t>(KeySet::PageKeys)), KeySet::PageKeys);
  EXPECT_EQ(keySetFromStored(static_cast<uint8_t>(KeySet::Arrows)), KeySet::Arrows);
}

TEST(KeySets, AnythingElseStoredFallsBackToTheKindleKeys) {
  // Erased NVS reads 0xFF; old or corrupted values must not break page turns.
  EXPECT_EQ(keySetFromStored(0xFF), KeySet::PageKeys);
  EXPECT_EQ(keySetFromStored(7), KeySet::PageKeys);
}
