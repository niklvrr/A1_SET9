#pragma once
#include <cstdint>
#include <string>
#include <algorithm>

namespace metrics {
inline uint64_t char_ops = 0;
inline void reset() { char_ops = 0; }
inline uint64_t get() { return char_ops; }

inline int char_at(const std::string& s, std::size_t d) {
    char_ops += 1;
    if (d < s.size()) return static_cast<unsigned char>(s[d]);
    return -1;
}

inline int char_at_raw(const std::string& s, std::size_t d) {
    if (d < s.size()) return static_cast<unsigned char>(s[d]);
    return -1;
}

inline bool less_counted(const std::string& a, const std::string& b) {
    std::size_t n = std::min(a.size(), b.size());
    for (std::size_t i = 0; i < n; ++i) {
        char_ops += 1;
        if (a[i] != b[i]) return static_cast<unsigned char>(a[i]) < static_cast<unsigned char>(b[i]);
    }
    char_ops += 1;
    return a.size() < b.size();
}
}
