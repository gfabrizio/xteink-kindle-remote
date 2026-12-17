#include "hid_descriptor.h"

namespace hid {
namespace {

// Short items: bSize in bits 0-1 (0, 1, 2 or 4 bytes), bType in 2-3, bTag in 4-7.
enum Type : uint8_t { Main = 0, Global = 1, Local = 2 };

enum MainTag : uint8_t { Input = 0x8, Output = 0x9, Collection = 0xA, Feature = 0xB, EndCollection = 0xC };
enum GlobalTag : uint8_t { UsagePage = 0x0, ReportSize = 0x7, ReportId = 0x8, ReportCount = 0x9 };
enum LocalTag : uint8_t { Usage = 0x0 };

constexpr uint8_t kCollectionApplication = 0x01;
constexpr uint32_t kMainConstantBit = 0x01;
constexpr uint32_t kMainVariableBit = 0x02;

uint32_t readValue(const uint8_t* p, const size_t len) {
  uint32_t v = 0;
  for (size_t i = 0; i < len; i++) v |= static_cast<uint32_t>(p[i]) << (8 * i);
  return v;
}

}  // namespace

Parsed parse(const uint8_t* data, const size_t size) {
  Parsed out;
  uint16_t usagePage = 0;
  uint32_t reportSize = 0;
  uint32_t reportCount = 0;
  uint8_t reportId = 0;
  uint32_t lastUsage = 0;

  size_t i = 0;
  while (i < size) {
    const uint8_t prefix = data[i];
    if (prefix == 0xFE) {
      out.error = "long items are not expected";
      return out;
    }
    static constexpr size_t kSizes[] = {0, 1, 2, 4};
    const size_t len = kSizes[prefix & 0x03];
    if (i + 1 + len > size) {
      out.error = "item runs past the end";
      return out;
    }
    const auto type = static_cast<Type>((prefix >> 2) & 0x03);
    const uint8_t tag = prefix >> 4;
    const uint32_t value = readValue(&data[i + 1], len);

    if (type == Global) {
      if (tag == UsagePage) usagePage = static_cast<uint16_t>(value);
      if (tag == ReportSize) reportSize = value;
      if (tag == ReportCount) reportCount = value;
      if (tag == ReportId) {
        if (value == 0) {
          out.error = "report ID 0 is reserved";
          return out;
        }
        reportId = static_cast<uint8_t>(value);
      }
    } else if (type == Local) {
      if (tag == Usage) lastUsage = (static_cast<uint32_t>(usagePage) << 16) | value;
    } else if (type == Main) {
      if (tag == Collection) {
        if (out.collectionDepth == 0 && value == kCollectionApplication) out.applicationUsages.push_back(lastUsage);
        out.collectionDepth++;
      } else if (tag == EndCollection) {
        out.collectionDepth--;
        if (out.collectionDepth < 0) {
          out.error = "End Collection without a Collection";
          return out;
        }
      } else if (tag == Input) {
        out.inputs[reportId].push_back(Field{usagePage, reportSize, reportCount, (value & kMainConstantBit) != 0,
                                             (value & kMainVariableBit) != 0});
      }
    }
    i += 1 + len;
  }
  return out;
}

uint32_t inputBits(const Parsed& parsed, const uint8_t reportId) {
  const auto it = parsed.inputs.find(reportId);
  if (it == parsed.inputs.end()) return 0;
  uint32_t bits = 0;
  for (const Field& f : it->second) bits += f.reportSize * f.reportCount;
  return bits;
}

}  // namespace hid
