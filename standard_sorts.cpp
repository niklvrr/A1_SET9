#include "sorts.hpp"
#include "sort_rng.hpp"
#include "metrics.hpp"
#include <algorithm>

void seed_sorts_rng(std::uint64_t seed) { sort_rng::seed(seed); }

namespace {

void qsort_rec(std::vector<std::string>& a, long lo, long hi) {
    if (lo >= hi) return;
    long n = hi - lo + 1;
    long pivot_idx = lo + static_cast<long>(sort_rng::pick(0, static_cast<std::size_t>(n - 1)));
    const std::string pivot = a[pivot_idx];

    long lt = lo, gt = hi;
    long i = lo;
    while (i <= gt) {
        const std::string& s = a[i];
        std::size_t k = 0;
        std::size_t lim = std::min(s.size(), pivot.size());
        int cmp = 0;
        while (k < lim) {
            metrics::char_ops += 1;
            if (s[k] != pivot[k]) { cmp = (static_cast<unsigned char>(s[k]) < static_cast<unsigned char>(pivot[k])) ? -1 : 1; break; }
            ++k;
        }
        if (cmp == 0 && k == lim) {
            metrics::char_ops += 1;
            if (s.size() < pivot.size()) cmp = -1;
            else if (s.size() > pivot.size()) cmp = 1;
        }
        if (cmp < 0)      std::swap(a[lt++], a[i++]);
        else if (cmp > 0) std::swap(a[i], a[gt--]);
        else              ++i;
    }
    qsort_rec(a, lo, lt - 1);
    qsort_rec(a, gt + 1, hi);
}

void merge(std::vector<std::string>& a, std::vector<std::string>& buf, long lo, long mid, long hi) {
    long i = lo, j = mid + 1, k = lo;
    while (i <= mid && j <= hi) {
        if (metrics::less_counted(a[j], a[i])) buf[k++] = std::move(a[j++]);
        else                                    buf[k++] = std::move(a[i++]);
    }
    while (i <= mid) buf[k++] = std::move(a[i++]);
    while (j <= hi)  buf[k++] = std::move(a[j++]);
    for (long t = lo; t <= hi; ++t) a[t] = std::move(buf[t]);
}

void msort_rec(std::vector<std::string>& a, std::vector<std::string>& buf, long lo, long hi) {
    if (lo >= hi) return;
    long mid = lo + (hi - lo) / 2;
    msort_rec(a, buf, lo, mid);
    msort_rec(a, buf, mid + 1, hi);
    merge(a, buf, lo, mid, hi);
}

}

void standard_quicksort(std::vector<std::string>& a) {
    if (a.size() < 2) return;
    qsort_rec(a, 0, static_cast<long>(a.size()) - 1);
}

void standard_mergesort(std::vector<std::string>& a) {
    if (a.size() < 2) return;
    std::vector<std::string> buf(a.size());
    msort_rec(a, buf, 0, static_cast<long>(a.size()) - 1);
}
