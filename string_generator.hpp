#pragma once
#include <string>
#include <vector>
#include <cstdint>
#include <random>

class StringGenerator {
public:
    static constexpr std::size_t kMinLen = 10;
    static constexpr std::size_t kMaxLen = 200;
    static constexpr std::size_t kMaxArraySize = 3000;
    static const std::string kAlphabet;

    explicit StringGenerator(std::uint64_t seed = 0xA15E79CULL);

    const std::vector<std::string>& random_pool() const { return random_pool_; }
    const std::vector<std::string>& reverse_pool() const { return reverse_pool_; }
    const std::vector<std::string>& almost_pool() const { return almost_pool_; }
    const std::vector<std::string>& prefix_pool() const { return prefix_pool_; }

    std::vector<std::string> random_subarray(std::size_t n) const;
    std::vector<std::string> reverse_subarray(std::size_t n) const;
    std::vector<std::string> almost_subarray(std::size_t n) const;
    std::vector<std::string> prefix_subarray(std::size_t n) const;

    std::string make_string(std::size_t len);
    std::string make_string_with_prefix(const std::string& prefix, std::size_t total_len);

private:
    void build_pools();

    std::mt19937_64 rng_;
    std::vector<std::string> random_pool_;
    std::vector<std::string> reverse_pool_;
    std::vector<std::string> almost_pool_;
    std::vector<std::string> prefix_pool_;
};
