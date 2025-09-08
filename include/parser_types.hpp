#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace PJ {

enum class BuiltinType : uint8_t {
  BOOL,
  UINT8,
  UINT16,
  UINT32,
  UINT64,
  INT8,
  INT16,
  INT32,
  INT64,
  FLOAT32,
  FLOAT64,
  TIME,
  DURATION,
  STRING,
  OTHER,
  UNDEFINED
};

// absolute time since epoch
struct Time {
  uint32_t sec = 0;
  uint32_t nsec = 0;
};

// relative time duration in nanoseconds
struct Duration {
  int64_t nsec = 0;
};

struct VarNumber {
  BuiltinType type = BuiltinType::UNDEFINED;
  // Value serialized as little endian.
  // 8 bytes is enough to hold a double or a uint64_t
  uint8_t data[8];
};

struct ConstBufferView {
  const uint8_t* data = nullptr;
  size_t size = 0;
};

struct BufferView {
  uint8_t* data = nullptr;
  size_t size = 0;
};

struct FlatMessage {
  std::vector<std::pair<std::string, VarNumber>> numbers;
  std::vector<std::pair<std::string, std::string>> strings;
  std::vector<std::pair<std::string, ConstBufferView>> blobs;
};

}  // namespace PJ