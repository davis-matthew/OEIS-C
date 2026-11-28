/*
 * A326071  Numbers k such that A325977(k) has a different sign as A325978(k).
 * https://oeis.org/A326071
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with sign(A325977(k)) != sign(A325978(k)), where
 *            A325977(k) = h-k, A325978(k) = k-sigma(k)+h,
 *            h=(usigma(k)+rad-sum(k))/2; found by sequential search with
 *            cache
 * Range:     u8 n <= 19, u16 n <= 2860, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *cache_v = NULL;
static size_t cache_cap = 0;
static size_t cache_len = 0;
static uint64_t cur_k = 1;

static int cmp_sign_seq(seq_t x, seq_t y) {
    if (x > y) return 1;
    if (x < y) return -1;
    return 0;
}

static bool differs(uint64_t k) {
    uint64_t m = k;
    seq_t sig = 1, usig = 1, rad = 1;
    for (uint64_t p = 2; p <= m / p; p += (p == 2 ? 1 : 2)) {
        if (m % p == 0) {
            seq_t pw = 1, s = 1;
            while (m % p == 0) {
                m /= p;
                pw *= (seq_t)p;
                s += pw;
            }
            sig *= s;
            usig *= (1 + pw);
            rad *= ((seq_t)p + 1);
        }
    }
    if (m > 1) {
        sig *= ((seq_t)m + 1);
        usig *= ((seq_t)m + 1);
        rad *= ((seq_t)m + 1);
    }
    seq_t h = (usig + rad) / 2;
    seq_t N = (seq_t)k;
    int s1 = cmp_sign_seq(h, N);          /* sign of A325977 */
    int s2 = cmp_sign_seq(N + h, sig);    /* sign of A325978 */
    return s1 != s2;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    while (cache_len < (size_t)n) {
        if (differs(cur_k)) {
            if (cache_len == cache_cap) {
                size_t nc = cache_cap ? cache_cap * 2 : 64;
                cache_v = mem_resize(seq_t, cache_v, nc);
                cache_cap = nc;
            }
            cache_v[cache_len++] = (seq_t)cur_k;
        }
        ++cur_k;
    }
    return cache_v[n - 1];
}
