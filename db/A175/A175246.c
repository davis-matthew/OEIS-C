/*
 * A175246  Those n where A175245(n) = 1.
 * https://oeis.org/A175246
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  base, nonn
 * Formula:   a(n) = n-th k >= 1 with A175245(k) = 1, found by direct search;
 *            A175245(k) = number of distinct positive binary substrings of k
 *            coprime to all the others
 * Range:     u8 n <= 64, u16 n <= 64, u32 n <= 64, u64 n <= 64, u128 n <= 64,
 *            big any n
 * Validated: partial, pass, 64 terms through n = 64 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

static uint64_t A175246_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

/* returns true iff exactly one substring value is coprime to all others */
static bool A175246_is_one(uint64_t n)
{
    uint64_t S[64 * 65 / 2];
    size_t cnt = 0;
    int len = 0;
    uint64_t t = n;
    while (t) { len++; t >>= 1; }
    for (int s = 0; s < len; ++s) {
        uint64_t v = 0;
        for (int e = s; e < len; ++e) {
            v = (v << 1) | ((n >> (len - 1 - e)) & 1ULL);
            if (v == 0) continue;
            bool present = false;
            for (size_t k = 0; k < cnt; ++k)
                if (S[k] == v) { present = true; break; }
            if (!present) S[cnt++] = v;
        }
    }
    int res = 0;
    for (size_t i = 0; i < cnt; ++i) {
        bool cop = true;
        for (size_t j = 0; j < cnt; ++j) {
            if (i == j) continue;
            if (A175246_gcd(S[i], S[j]) != 1) { cop = false; break; }
        }
        if (cop) { if (++res > 1) return false; }
    }
    return res == 1;
}

seq_t a(idx_t n)
{
    static idx_t c_idx = 0;      /* index of cached term */
    static uint64_t c_val = 0;   /* value of cached term */
    idx_t idx = 0;
    uint64_t v = 0;
    if (c_idx != 0 && c_idx <= n) { idx = c_idx; v = c_val; }
    while (idx < n) {
        ++v;
        if (A175246_is_one(v)) ++idx;
    }
    c_idx = idx;
    c_val = v;
    return (seq_t)v;
}
