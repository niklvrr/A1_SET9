#include "string_sort_tester.hpp"
#include "metrics.hpp"
#include "sorts.hpp"
#include <algorithm>
#include <chrono>

static double median_d(std::vector<double> v) {
    std::sort(v.begin(), v.end());
    std::size_t n = v.size();
    if (n & 1) return v[n / 2];
    return 0.5 * (v[n / 2 - 1] + v[n / 2]);
}
static std::uint64_t median_u(std::vector<std::uint64_t> v) {
    std::sort(v.begin(), v.end());
    std::size_t n = v.size();
    if (n & 1) return v[n / 2];
    return (v[n / 2 - 1] + v[n / 2]) / 2;
}

SortResult StringSortTester::measure(const SortFn& sort,
                                     const std::vector<std::string>& input,
                                     std::uint64_t base_seed) const {
    std::vector<double> times;
    std::vector<std::uint64_t> ops;
    times.reserve(runs_);
    ops.reserve(runs_);

    for (int r = 0; r < runs_; ++r) {
        std::vector<std::string> data = input;
        seed_sorts_rng(base_seed + r);
        metrics::reset();
        auto t0 = std::chrono::high_resolution_clock::now();
        sort(data);
        auto t1 = std::chrono::high_resolution_clock::now();
        double us = std::chrono::duration<double, std::micro>(t1 - t0).count();
        times.push_back(us);
        ops.push_back(metrics::get());
    }
    return { median_d(std::move(times)), median_u(std::move(ops)) };
}
