#pragma once

// A small HID report-descriptor reader, just enough to check what a host
// (the Kindle) will make of kReportMap: which report IDs exist, how many input
// bits each carries, and whether the collections are balanced.

#include <cstddef>
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace hid {

struct Field {
  uint16_t usagePage;
  uint32_t reportSize;   // bits per element
  uint32_t reportCount;  // elements
  bool constant;         // padding, not data
  bool variable;         // one bit/value per usage (vs. an array of usages)
};

struct Parsed {
  std::map<uint8_t, std::vector<Field>> inputs;  // by report ID
  std::vector<uint32_t> applicationUsages;       // usage of each top-level collection
  int collectionDepth = 0;                       // 0 when balanced
  std::string error;                             // empty when the descriptor read cleanly
};

Parsed parse(const uint8_t* data, size_t size);

// Total input bits of one report ID.
uint32_t inputBits(const Parsed& parsed, uint8_t reportId);

}  // namespace hid
