#pragma once
#include <string>
#include <vector>
#include <functional>
#include <cstdint>

struct SortResult {
    double time_us;
    std::uint64_t char_ops;
};

class StringSortTester {
public:
    using SortFn = std::function<void(std::vector<std::string>&)>;

    StringSortTester(int runs = 5) : runs_(runs) {}

    SortResult measure(const SortFn& sort, const std::vector<std::string>& input,
                       std::uint64_t base_seed) const;

    int runs() const { return runs_; }

private:
    int runs_;
};
