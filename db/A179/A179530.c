/*
 * A179530  Smallest of 12 consecutive numbers containing exactly n terms of
 *          A083207.
 * https://oeis.org/A179530
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  fini, more, nonn
 * Formula:   a(n) = least m such that exactly n of m..m+11 are Zumkeller
 *            numbers (A083207); computed by a sliding-window search. a(n)=0
 *            for n>12 or n<1
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 6, u64 n <= 6, u128 n <= 6,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   factor_uint64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/factor_uint64.h"

static void A179530_gen(int idx, uint64_t cur, const uint64_t *fac, const int *ex,
                        int cnt, uint64_t *arr, size_t *pos)
{
    if (idx == cnt) { arr[(*pos)++] = cur; return; }
    uint64_t val = cur;
    for (int e = 0; e <= ex[idx]; ++e) {
        A179530_gen(idx + 1, val, fac, ex, cnt, arr, pos);
        val *= fac[idx];
    }
}

static bool A179530_is_zum(uint64_t n)
{
    if (n <= 2) return false;
    uint64_t fac[20];
    int ex[20];
    int cnt = 0;
    factor_uint64(n, fac, ex, &cnt);
    if (cnt == 0) return false;
    unsigned __int128 sigma = 1;
    size_t tau = 1;
    for (int i = 0; i < cnt; ++i) {
        unsigned __int128 pp = 1, s = 1;
        for (int j = 0; j < ex[i]; ++j) { pp *= fac[i]; s += pp; }
        sigma *= s;
        tau *= (size_t)(ex[i] + 1);
    }
    if (sigma & 1) return false;
    if (sigma < (unsigned __int128)2 * n) return false;
    uint64_t target = (uint64_t)(sigma >> 1);
    uint64_t *divs = (uint64_t *)calloc(tau, sizeof(uint64_t));
    if (!divs) abort();
    size_t dc = 0;
    A179530_gen(0, 1ULL, fac, ex, cnt, divs, &dc);
    size_t bl = (size_t)(target >> 6) + 1;
    uint64_t *bits = (uint64_t *)calloc(bl, sizeof(uint64_t));
    if (!bits) abort();
    bits[0] = 1ULL;
    for (size_t i = 0; i < dc; ++i) {
        uint64_t d = divs[i];
        if (d > target) continue;
        size_t ws = (size_t)(d >> 6);
        unsigned bs = (unsigned)(d & 63ULL);
        for (size_t j = bl; j-- > 0; ) {
            uint64_t v = bits[j];
            if (!v) continue;
            size_t k = j + ws;
            if (k >= bl) continue;
            if (bs == 0) bits[k] |= v;
            else {
                bits[k] |= v << bs;
                if (k + 1 < bl) bits[k + 1] |= v >> (64 - bs);
            }
        }
    }
    bool ok = ((bits[target >> 6] >> (target & 63ULL)) & 1ULL) != 0;
    free(bits);
    free(divs);
    return ok;
}

static uint64_t A179530_first[13];
static bool A179530_found[13];
static bool A179530_init = false;
static uint64_t A179530_m = 1;
static unsigned A179530_mask = 0;

seq_t a(idx_t n)
{
    if (n < 1 || n > 12) return 0;
    if (!A179530_init) {
        A179530_init = true;
        A179530_m = 1;
        A179530_mask = 0;
        for (int i = 0; i < 12; ++i)
            if (A179530_is_zum((uint64_t)(1 + i))) A179530_mask |= (1u << i);
    }
    while (!A179530_found[n]) {
        int c = 0;
        unsigned t = A179530_mask;
        while (t) { c += (int)(t & 1u); t >>= 1; }
        if (c >= 1 && c <= 12 && !A179530_found[c]) {
            A179530_found[c] = true;
            A179530_first[c] = A179530_m;
        }
        if (A179530_found[n]) break;
        A179530_mask >>= 1;
        if (A179530_is_zum(A179530_m + 12)) A179530_mask |= (1u << 11);
        ++A179530_m;
    }
    return (seq_t)A179530_first[n];
}
