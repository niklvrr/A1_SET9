#include "string_generator.hpp"
#include <algorithm>

const std::string StringGenerator::kAlphabet =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
    "abcdefghijklmnopqrstuvwxyz"
    "0123456789"
    "!@#%:;^&*()-.";

StringGenerator::StringGenerator(std::uint64_t seed) : rng_(seed) {
    build_pools();
}

std::string StringGenerator::make_string(std::size_t len) {
    std::string s(len, ' ');
    std::uniform_int_distribution<std::size_t> dist(0, kAlphabet.size() - 1);
    for (std::size_t i = 0; i < len; ++i) s[i] = kAlphabet[dist(rng_)];
    return s;
}

std::string StringGenerator::make_string_with_prefix(const std::string& prefix, std::size_t total_len) {
    if (total_len <= prefix.size()) return prefix.substr(0, total_len);
    std::string s = prefix;
    s.reserve(total_len);
    std::uniform_int_distribution<std::size_t> dist(0, kAlphabet.size() - 1);
    for (std::size_t i = prefix.size(); i < total_len; ++i) s.push_back(kAlphabet[dist(rng_)]);
    return s;
}

void StringGenerator::build_pools() {
    std::uniform_int_distribution<std::size_t> len_dist(kMinLen, kMaxLen);

    random_pool_.reserve(kMaxArraySize);
    for (std::size_t i = 0; i < kMaxArraySize; ++i) {
        random_pool_.push_back(make_string(len_dist(rng_)));
    }

    std::vector<std::string> sorted_pool = random_pool_;
    std::sort(sorted_pool.begin(), sorted_pool.end());

    reverse_pool_ = sorted_pool;
    std::reverse(reverse_pool_.begin(), reverse_pool_.end());

    almost_pool_ = sorted_pool;
    std::size_t swaps = std::max<std::size_t>(1, almost_pool_.size() / 20);
    std::uniform_int_distribution<std::size_t> idx_dist(0, almost_pool_.size() - 1);
    for (std::size_t k = 0; k < swaps; ++k) {
        std::size_t i = idx_dist(rng_);
        std::size_t j = idx_dist(rng_);
        std::swap(almost_pool_[i], almost_pool_[j]);
    }

    constexpr std::size_t kPrefixLen = 30;
    constexpr std::size_t kNumPrefixes = 12;
    std::vector<std::string> prefixes;
    prefixes.reserve(kNumPrefixes);
    for (std::size_t i = 0; i < kNumPrefixes; ++i) prefixes.push_back(make_string(kPrefixLen));
    prefix_pool_.reserve(kMaxArraySize);
    std::uniform_int_distribution<std::size_t> pfx_dist(0, kNumPrefixes - 1);
    std::uniform_int_distribution<std::size_t> tail_dist(kPrefixLen, kMaxLen);
    for (std::size_t i = 0; i < kMaxArraySize; ++i) {
        const auto& p = prefixes[pfx_dist(rng_)];
        prefix_pool_.push_back(make_string_with_prefix(p, tail_dist(rng_)));
    }
}

std::vector<std::string> StringGenerator::random_subarray(std::size_t n) const {
    return std::vector<std::string>(random_pool_.begin(), random_pool_.begin() + n);
}

std::vector<std::string> StringGenerator::reverse_subarray(std::size_t n) const {
    return std::vector<std::string>(reverse_pool_.begin(), reverse_pool_.begin() + n);
}

std::vector<std::string> StringGenerator::almost_subarray(std::size_t n) const {
    return std::vector<std::string>(almost_pool_.begin(), almost_pool_.begin() + n);
}

std::vector<std::string> StringGenerator::prefix_subarray(std::size_t n) const {
    return std::vector<std::string>(prefix_pool_.begin(), prefix_pool_.begin() + n);
}
