#include "string_generator.hpp"
#include "string_sort_tester.hpp"
#include "sorts.hpp"
#include "metrics.hpp"

#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

namespace {

bool is_sorted_strings(const std::vector<std::string>& v) {
    for (std::size_t i = 1; i < v.size(); ++i) {
        if (v[i] < v[i - 1]) return false;
    }
    return true;
}

struct AlgoSpec {
    const char* name;
    StringSortTester::SortFn fn;
};

}

int main(int argc, char** argv) {
    const char* csv_path = (argc > 1) ? argv[1] : "results.csv";
    StringGenerator gen(42);
    StringSortTester tester(5);

    std::vector<AlgoSpec> algos = {
        { "std_quicksort",  standard_quicksort },
        { "std_mergesort",  standard_mergesort },
        { "string_qsort",   string_quicksort },
        { "string_msort",   string_mergesort },
        { "msd_radix",      msd_radix_sort },
        { "msd_radix_qs",   msd_radix_quick_sort },
    };

    struct Case { const char* name; std::vector<std::string>(StringGenerator::*fn)(std::size_t) const; };
    Case cases[] = {
        { "random",  &StringGenerator::random_subarray },
        { "reverse", &StringGenerator::reverse_subarray },
        { "almost",  &StringGenerator::almost_subarray },
        { "prefix",  &StringGenerator::prefix_subarray },
    };

    std::ofstream out(csv_path);
    out << "array_type,n,algorithm,time_us,char_ops\n";

    std::cerr << "Running 30 sizes x 4 types x 6 algos x 5 runs ...\n";

    for (std::size_t n = 100; n <= 3000; n += 100) {
        for (const auto& c : cases) {
            std::vector<std::string> input = (gen.*c.fn)(n);
            for (const auto& algo : algos) {
                SortResult r = tester.measure(algo.fn, input, 0xBEEFCAFE);

                {
                    std::vector<std::string> verify = input;
                    seed_sorts_rng(0xBEEFCAFE);
                    metrics::reset();
                    algo.fn(verify);
                    if (!is_sorted_strings(verify)) {
                        std::fprintf(stderr, "FAIL: %s on %s n=%zu produced unsorted output\n",
                                     algo.name, c.name, n);
                        return 1;
                    }
                }
                out << c.name << "," << n << "," << algo.name << ","
                    << r.time_us << "," << r.char_ops << "\n";
            }
        }
        std::cerr << "  n=" << n << " done\n";
    }
    out.close();
    std::cerr << "Wrote " << csv_path << "\n";
    return 0;
}
