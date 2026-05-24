#include "sorts.hpp"
#include "sort_rng.hpp"
#include "metrics.hpp"
#include <algorithm>
#include <utility>

namespace {

struct LCPSorted {
    std::vector<std::string> v;
    std::vector<std::size_t> lcp;
};

std::pair<int, std::size_t> lcp_compare(const std::string& a, const std::string& b, std::size_t h) {
    std::size_t na = a.size(), nb = b.size(), lim = std::min(na, nb);
    while (h < lim) {
        metrics::char_ops += 1;
        if (a[h] != b[h])
            return { (unsigned char)a[h] < (unsigned char)b[h] ? -1 : 1, h };
        ++h;
    }
    if (na == nb) return {0, h};
    metrics::char_ops += 1;
    return { na < nb ? -1 : 1, h };
}

LCPSorted merge_lcp(LCPSorted L, LCPSorted M) {
    std::size_t nL = L.v.size(), nM = M.v.size();
    LCPSorted out;
    out.v.reserve(nL + nM);
    out.lcp.reserve(nL + nM);
    std::size_t i = 0, j = 0, h_pair = 0;
    enum Last { NONE, FROM_L, FROM_R } last = NONE;
    while (i < nL && j < nM) {
        auto [cmp, h_full] = lcp_compare(L.v[i], M.v[j], h_pair);
        if (cmp <= 0) {
            std::size_t lp;
            if (last == NONE)        lp = 0;
            else if (last == FROM_L) lp = L.lcp[i];
            else                     lp = std::min(M.lcp[j], h_full);
            out.v.push_back(std::move(L.v[i]));
            out.lcp.push_back(lp);
            ++i; last = FROM_L;
            if (i < nL) h_pair = std::min(L.lcp[i], h_full);
        } else {
            std::size_t lp;
            if (last == NONE)        lp = 0;
            else if (last == FROM_R) lp = M.lcp[j];
            else                     lp = std::min(L.lcp[i], h_full);
            out.v.push_back(std::move(M.v[j]));
            out.lcp.push_back(lp);
            ++j; last = FROM_R;
            if (j < nM) h_pair = std::min(M.lcp[j], h_full);
        }
    }
    while (i < nL) {
        std::size_t lp;
        if (last == FROM_L)         lp = L.lcp[i];
        else if (last == NONE)      lp = 0;
        else {
            auto pr = lcp_compare(out.v.back(), L.v[i], 0);
            lp = pr.second;
        }
        out.v.push_back(std::move(L.v[i]));
        out.lcp.push_back(lp);
        last = FROM_L; ++i;
    }
    while (j < nM) {
        std::size_t lp;
        if (last == FROM_R)         lp = M.lcp[j];
        else if (last == NONE)      lp = 0;
        else {
            auto pr = lcp_compare(out.v.back(), M.v[j], 0);
            lp = pr.second;
        }
        out.v.push_back(std::move(M.v[j]));
        out.lcp.push_back(lp);
        last = FROM_R; ++j;
    }
    return out;
}

LCPSorted ms_rec(std::vector<std::string>& a, long lo, long hi) {
    if (lo == hi) {
        LCPSorted leaf;
        leaf.v.push_back(std::move(a[lo]));
        leaf.lcp.push_back(0);
        return leaf;
    }
    long mid = lo + (hi - lo) / 2;
    return merge_lcp(ms_rec(a, lo, mid), ms_rec(a, mid + 1, hi));
}

void sq_rec(std::vector<std::string>& a, long lo, long hi, std::size_t d) {
    if (lo >= hi) return;
    long n = hi - lo + 1;
    long pivot_idx = lo + static_cast<long>(sort_rng::pick(0, static_cast<std::size_t>(n - 1)));
    std::swap(a[lo], a[pivot_idx]);
    int v = metrics::char_at_raw(a[lo], d);
    long lt = lo, gt = hi, i = lo + 1;
    while (i <= gt) {
        int t = metrics::char_at(a[i], d);
        if (t < v)      std::swap(a[lt++], a[i++]);
        else if (t > v) std::swap(a[i], a[gt--]);
        else            ++i;
    }
    sq_rec(a, lo, lt - 1, d);
    if (v >= 0) sq_rec(a, lt, gt, d + 1);
    sq_rec(a, gt + 1, hi, d);
}

constexpr int R = 256;
constexpr long THRESHOLD = 74;

void msd_rec(std::vector<std::string>& a, std::vector<std::string>& aux,
             long lo, long hi, std::size_t d) {
    if (hi <= lo) return;
    std::vector<long> count(R + 2, 0);
    for (long i = lo; i <= hi; ++i)
        count[metrics::char_at(a[i], d) + 2]++;
    for (int r = 0; r < R + 1; ++r)
        count[r + 1] += count[r];
    for (long i = lo; i <= hi; ++i)
        aux[lo + count[metrics::char_at(a[i], d) + 1]++] = std::move(a[i]);
    for (long i = lo; i <= hi; ++i)
        a[i] = std::move(aux[i]);
    for (int r = 0; r < R; ++r)
        msd_rec(a, aux, lo + count[r], lo + count[r + 1] - 1, d + 1);
}

void msd_qs_rec(std::vector<std::string>& a, std::vector<std::string>& aux,
                long lo, long hi, std::size_t d) {
    if (hi <= lo) return;
    if (hi - lo + 1 < THRESHOLD) { sq_rec(a, lo, hi, d); return; }
    std::vector<long> count(R + 2, 0);
    for (long i = lo; i <= hi; ++i)
        count[metrics::char_at(a[i], d) + 2]++;
    for (int r = 0; r < R + 1; ++r)
        count[r + 1] += count[r];
    for (long i = lo; i <= hi; ++i)
        aux[lo + count[metrics::char_at(a[i], d) + 1]++] = std::move(a[i]);
    for (long i = lo; i <= hi; ++i)
        a[i] = std::move(aux[i]);
    for (int r = 0; r < R; ++r)
        msd_qs_rec(a, aux, lo + count[r], lo + count[r + 1] - 1, d + 1);
}

}

void string_quicksort(std::vector<std::string>& a) {
    if (a.size() < 2) return;
    sq_rec(a, 0, static_cast<long>(a.size()) - 1, 0);
}

void string_mergesort(std::vector<std::string>& a) {
    if (a.size() < 2) return;
    LCPSorted result = ms_rec(a, 0, static_cast<long>(a.size()) - 1);
    a = std::move(result.v);
}

void msd_radix_sort(std::vector<std::string>& a) {
    if (a.size() < 2) return;
    std::vector<std::string> aux(a.size());
    msd_rec(a, aux, 0, static_cast<long>(a.size()) - 1, 0);
}

void msd_radix_quick_sort(std::vector<std::string>& a) {
    if (a.size() < 2) return;
    std::vector<std::string> aux(a.size());
    msd_qs_rec(a, aux, 0, static_cast<long>(a.size()) - 1, 0);
}
