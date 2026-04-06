#pragma once
#include <vector>
#include <cstdint>
#include <cstddef>


inline uint32_t read_uint32_le(const std::vector<unsigned char>& buf, size_t index) {
    return static_cast<uint32_t>(buf[index]) |
        (static_cast<uint32_t>(buf[index + 1]) << 8) |
        (static_cast<uint32_t>(buf[index + 2]) << 16) |
        (static_cast<uint32_t>(buf[index + 3]) << 24);
}

inline uint16_t read_uint16_le(const std::vector<unsigned char>& buf, size_t index) {
    return static_cast<uint16_t>(buf[index]) |
        (static_cast<uint16_t>(buf[index + 1]) << 8);
}