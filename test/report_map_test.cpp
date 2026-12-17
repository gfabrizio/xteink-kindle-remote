// The HID report map, read the way a host reads it.

#include <gtest/gtest.h>

#include "KindleClickProtocol.h"
#include "hid_descriptor.h"

using namespace kindleremote;

namespace {

constexpr uint32_t kGenericDesktopKeyboard = 0x00010006;
constexpr uint16_t kKeyboardPage = 0x07;
constexpr uint16_t kConsumerPage = 0x0C;

hid::Parsed parsedMap() { return hid::parse(kReportMap, sizeof(kReportMap)); }

}  // namespace

TEST(ReportMap, ReadsCleanlyWithBalancedCollections) {
  const auto parsed = parsedMap();
  EXPECT_EQ(parsed.error, "");
  EXPECT_EQ(parsed.collectionDepth, 0);
}

TEST(ReportMap, IsOneKeyboardApplication) {
  const auto parsed = parsedMap();
  ASSERT_EQ(parsed.applicationUsages.size(), 1u);
  EXPECT_EQ(parsed.applicationUsages[0], kGenericDesktopKeyboard);
}

// A Kindle ignores reports without an ID (report ID 0).
TEST(ReportMap, HasInputOnlyUnderReportId1) {
  const auto parsed = parsedMap();
  ASSERT_EQ(parsed.inputs.size(), 1u);
  EXPECT_EQ(parsed.inputs.begin()->first, kReportId);
  EXPECT_EQ(kReportId, 1);
}

// The bytes the firmware sends must be exactly the report the map declares.
TEST(ReportMap, DeclaresTheReportSizeTheFirmwareSends) {
  EXPECT_EQ(hid::inputBits(parsedMap(), kReportId), kReportSize * 8);
}

TEST(ReportMap, LaysOutModifiersReservedKeysThenConsumer) {
  const auto fields = parsedMap().inputs.at(kReportId);
  ASSERT_EQ(fields.size(), 4u);

  // Byte 0: eight modifier bits.
  EXPECT_EQ(fields[0].usagePage, kKeyboardPage);
  EXPECT_EQ(fields[0].reportSize * fields[0].reportCount, 8u);
  EXPECT_TRUE(fields[0].variable);

  // Byte 1: reserved.
  EXPECT_TRUE(fields[1].constant);
  EXPECT_EQ(fields[1].reportSize * fields[1].reportCount, 8u);

  // Bytes 2-7: six key slots (an array of usages), the first at kFirstKeySlot.
  EXPECT_EQ(fields[2].usagePage, kKeyboardPage);
  EXPECT_EQ(fields[2].reportSize, 8u);
  EXPECT_EQ(fields[2].reportCount, 6u);
  EXPECT_FALSE(fields[2].variable);
  EXPECT_EQ(kFirstKeySlot, 2u);

  // Bytes 8-9: one 16-bit consumer usage.
  EXPECT_EQ(fields[3].usagePage, kConsumerPage);
  EXPECT_EQ(fields[3].reportSize, 16u);
  EXPECT_EQ(fields[3].reportCount, 1u);
}

// The reader itself: it has to reject what a host would reject.
TEST(HidDescriptorReader, RejectsReportIdZero) {
  const uint8_t map[] = {0x85, 0x00};
  EXPECT_NE(hid::parse(map, sizeof(map)).error, "");
}

TEST(HidDescriptorReader, RejectsAnUnopenedEndCollection) {
  const uint8_t map[] = {0xC0};
  EXPECT_NE(hid::parse(map, sizeof(map)).error, "");
}

TEST(HidDescriptorReader, RejectsATruncatedItem) {
  const uint8_t map[] = {0x26, 0xFF};  // a 2-byte item with one byte left
  EXPECT_NE(hid::parse(map, sizeof(map)).error, "");
}

TEST(HidDescriptorReader, ReportsAnOpenCollection) {
  const uint8_t map[] = {0x09, 0x06, 0xA1, 0x01};
  EXPECT_EQ(hid::parse(map, sizeof(map)).collectionDepth, 1);
}
