#pragma once

// Everything the Kindle needs to see to accept the Xteink as a Kindle Click
// page-turn remote, and the screen's button logic, as plain constexpr C++.
//
// This header has no Arduino or Bluetooth dependency on purpose: the firmware
// uses it on the device and test/ checks it on a computer.

#include <array>
#include <cstddef>
#include <cstdint>

namespace kindleremote {

// The name the Kindle lists under Settings > Bluetooth.
inline constexpr char kDeviceName[] = "Xteink Remote";

// --- How the Kindle recognises a Kindle Click --------------------------------
//
// A Kindle only lists Bluetooth remotes that identify as Amazon's Kindle Click:
// Amazon's company ID followed by the Click's product ID in the advertisement,
// and the same pair in the PnP ID characteristic of the Device Information
// service.
inline constexpr uint16_t kAmazonCompanyId = 0x0171;
inline constexpr uint16_t kKindleClickProductId = 0x0443;
inline constexpr uint16_t kProductVersion = 0x0100;  // 1.0

// Advertisement manufacturer data: company ID little-endian (as the Bluetooth
// spec wants for every company ID), then the product ID big-endian, which is
// the order the Kindle Click itself sends.
constexpr std::array<uint8_t, 4> manufacturerData() {
  return {static_cast<uint8_t>(kAmazonCompanyId & 0xFF), static_cast<uint8_t>(kAmazonCompanyId >> 8),
          static_cast<uint8_t>(kKindleClickProductId >> 8), static_cast<uint8_t>(kKindleClickProductId & 0xFF)};
}

// PnP ID characteristic (0x2A50): vendor ID source, then vendor ID, product ID
// and version, each little-endian.
inline constexpr uint8_t kVendorIdSourceBluetoothSig = 0x01;
constexpr std::array<uint8_t, 7> pnpId() {
  return {kVendorIdSourceBluetoothSig,
          static_cast<uint8_t>(kAmazonCompanyId & 0xFF),
          static_cast<uint8_t>(kAmazonCompanyId >> 8),
          static_cast<uint8_t>(kKindleClickProductId & 0xFF),
          static_cast<uint8_t>(kKindleClickProductId >> 8),
          static_cast<uint8_t>(kProductVersion & 0xFF),
          static_cast<uint8_t>(kProductVersion >> 8)};
}

// --- The HID report ----------------------------------------------------------
//
// A keyboard with report ID 1 (a Kindle ignores report ID 0): one modifier
// byte, one reserved byte, six key slots, then one 16-bit consumer usage.
// Same layout as the Open-Kindle-Click-Android project (Apache-2.0), which
// mirrors Amazon's remote.
inline constexpr uint8_t kReportId = 1;

// clang-format off
inline constexpr uint8_t kReportMap[] = {
    0x05, 0x01,        // Usage Page (Generic Desktop)
    0x09, 0x06,        // Usage (Keyboard)
    0xA1, 0x01,        // Collection (Application)
    0x85, kReportId,   //   Report ID (1)
    0x05, 0x07,        //   Usage Page (Keyboard/Keypad)
    0x19, 0xE0,        //   Usage Minimum (Left Control)
    0x29, 0xE7,        //   Usage Maximum (Right GUI)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x01,        //   Logical Maximum (1)
    0x75, 0x01,        //   Report Size (1)
    0x95, 0x08,        //   Report Count (8)
    0x81, 0x02,        //   Input (Data, Variable, Absolute): modifiers
    0x95, 0x01,        //   Report Count (1)
    0x75, 0x08,        //   Report Size (8)
    0x81, 0x01,        //   Input (Constant): reserved
    0x95, 0x06,        //   Report Count (6)
    0x75, 0x08,        //   Report Size (8)
    0x15, 0x00,        //   Logical Minimum (0)
    0x25, 0x65,        //   Logical Maximum (101)
    0x05, 0x07,        //   Usage Page (Keyboard/Keypad)
    0x19, 0x00,        //   Usage Minimum (0)
    0x29, 0x65,        //   Usage Maximum (101)
    0x81, 0x00,        //   Input (Data, Array): keys
    0x05, 0x0C,        //   Usage Page (Consumer)
    0x95, 0x01,        //   Report Count (1)
    0x75, 0x10,        //   Report Size (16)
    0x15, 0x00,        //   Logical Minimum (0)
    0x26, 0xFF, 0x03,  //   Logical Maximum (1023)
    0x19, 0x00,        //   Usage Minimum (0)
    0x2A, 0xFF, 0x03,  //   Usage Maximum (1023)
    0x81, 0x00,        //   Input (Data, Array): consumer usage
    0xC0,              // End Collection
};
// clang-format on

// Bytes of one input report, without the report ID (the GATT characteristic
// already says which report it is): modifiers, reserved, 6 keys, 2 consumer.
inline constexpr size_t kReportSize = 10;
inline constexpr size_t kFirstKeySlot = 2;
using Report = std::array<uint8_t, kReportSize>;

// HID usages on the Keyboard/Keypad page.
inline constexpr uint8_t kKeyPageUp = 0x4B;
inline constexpr uint8_t kKeyPageDown = 0x4E;
inline constexpr uint8_t kKeyRightArrow = 0x4F;
inline constexpr uint8_t kKeyLeftArrow = 0x50;

constexpr Report keyDownReport(const uint8_t key) {
  Report r{};
  r[kFirstKeySlot] = key;
  return r;
}

constexpr Report keysUpReport() { return Report{}; }

// --- Which keys a page turn sends ---------------------------------------------
//
// A Kindle turns pages on Page Down / Page Up. Other readers and tablet apps
// often want the arrow keys instead, so the user can switch.
enum class KeySet : uint8_t { PageKeys = 0, Arrows = 1 };
enum class Turn : uint8_t { Next, Previous };

constexpr uint8_t keyFor(const KeySet set, const Turn turn) {
  if (set == KeySet::Arrows) return turn == Turn::Next ? kKeyRightArrow : kKeyLeftArrow;
  return turn == Turn::Next ? kKeyPageDown : kKeyPageUp;
}

constexpr KeySet otherKeySet(const KeySet set) {
  return set == KeySet::PageKeys ? KeySet::Arrows : KeySet::PageKeys;
}

// Anything else read back from storage falls back to the Kindle's keys.
constexpr KeySet keySetFromStored(const uint8_t stored) {
  return stored == static_cast<uint8_t>(KeySet::Arrows) ? KeySet::Arrows : KeySet::PageKeys;
}

// --- Advertisement -------------------------------------------------------------

inline constexpr uint16_t kHidServiceUuid = 0x1812;
inline constexpr uint16_t kBatteryServiceUuid = 0x180F;
inline constexpr size_t kMaxAdvertisementBytes = 31;

// Bytes the advertisement takes: flags, the HID service UUID, the manufacturer
// data and the complete name, each as one length + type + payload field.
constexpr size_t advertisementSize() {
  constexpr size_t header = 2;  // length byte + AD type byte
  constexpr size_t flags = header + 1;
  constexpr size_t services = header + 2;
  constexpr size_t manufacturer = header + manufacturerData().size();
  constexpr size_t name = header + sizeof(kDeviceName) - 1;
  return flags + services + manufacturer + name;
}
static_assert(advertisementSize() <= kMaxAdvertisementBytes, "the advertisement does not fit in 31 bytes");

// --- Connection state, as the screen shows it ---------------------------------

enum class Link : uint8_t {
  RadioOff,  // Bluetooth could not start (or is stopping)
  Waiting,   // visible, nothing connected
  Pairing,   // connected, link not encrypted yet
  Ready,     // connected and paired: page turns go through
};

constexpr Link linkFor(const bool radioOn, const bool connected, const bool encrypted) {
  if (!radioOn) return Link::RadioOff;
  if (!connected) return Link::Waiting;
  return encrypted ? Link::Ready : Link::Pairing;
}

// The Xteink stays awake while a reader is connected: someone reading a comic
// page can take longer than the auto-sleep timeout without pressing anything.
// The Kindle drops the link when it sleeps, and auto-sleep applies again.
constexpr bool keepAwake(const Link link) { return link == Link::Pairing || link == Link::Ready; }

// --- Buttons on the Kindle Remote screen ---------------------------------------

inline constexpr uint32_t kForgetHoldMs = 3000;

// What the buttons did this loop pass.
struct ButtonsThisPass {
  bool nextPressed = false;      // Right, Down or the "page forward" side button
  bool previousPressed = false;  // Left, Up or the "page back" side button
  bool backReleased = false;
  bool confirmReleased = false;
  uint32_t confirmHeldMs = 0;  // how long Confirm was held, read on its release
};

enum class Command : uint8_t { None, NextPage, PreviousPage, SwitchKeys, ForgetPairings, Leave };

// Page turns win over everything else, so a fast reader never waits for the
// screen. A long Confirm forgets the pairings; a short one switches the keys.
constexpr Command commandFor(const ButtonsThisPass& b) {
  if (b.nextPressed) return Command::NextPage;
  if (b.previousPressed) return Command::PreviousPage;
  if (b.backReleased) return Command::Leave;
  if (b.confirmReleased) return b.confirmHeldMs >= kForgetHoldMs ? Command::ForgetPairings : Command::SwitchKeys;
  return Command::None;
}

}  // namespace kindleremote
