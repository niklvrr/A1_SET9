#pragma once
#include <random>
#include <cstdint>

namespace sort_rng {
inline std::mt19937_64& engine() {
    static std::mt19937_64 e(0xC0FFEEULL);
    return e;
}
inline void seed(std::uint64_t s) { engine().seed(s); }
inline std::size_t pick(std::size_t lo, std::size_t hi) {
    std::uniform_int_distribution<std::size_t> d(lo, hi);
    return d(engine());
}
}
