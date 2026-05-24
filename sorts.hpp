#pragma once
#include <string>
#include <vector>
#include <cstdint>

void seed_sorts_rng(std::uint64_t seed);

void standard_quicksort(std::vector<std::string>& a);
void standard_mergesort(std::vector<std::string>& a);

void string_quicksort(std::vector<std::string>& a);
void string_mergesort(std::vector<std::string>& a);
void msd_radix_sort(std::vector<std::string>& a);
void msd_radix_quick_sort(std::vector<std::string>& a);
