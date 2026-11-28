/*
 * A368995  Numbers k for which A342001(k) is a multiple of four.
 * https://oeis.org/A368995
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A342001(k) == 0 (mod 4), where
 *            A342001(k) = Sum_{p^v || k} v*rad(k)/p; found by incremental
 *            search with a cache
 * Range:     u8 n <= 50, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static uint64_t A368995_d(uint64_t n)
{
    if (n <= 1) return 0;
    uint64_t pr[64], ex[64];
    int c = 0;
    uint64_t t = n;
    for (uint64_t p = 2; p <= t / p; ++p) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) { t /= p; ++e; }
            pr[c] = p; ex[c] = e; ++c;
        }
    }
    if (t > 1) { pr[c] = t; ex[c] = 1; ++c; }
    uint64_t rad = 1;
    for (int i = 0; i < c; ++i) rad *= pr[i];
    uint64_t s = 0;
    for (int i = 0; i < c; ++i) s += ex[i] * (rad / pr[i]);
    return s;
}

seq_t a(idx_t n)
{
    static uint64_t *cache = 0;
    static uint64_t cnt = 0, cap = 0, next_k = 1;
    while (cnt < (uint64_t)n) {
        uint64_t k = next_k++;
        if ((A368995_d(k) & 3u) == 0) {
            if (cnt == cap) {
                cap = cap ? cap * 2 : 1024;
                cache = (uint64_t *)realloc(cache, cap * sizeof(uint64_t));
            }
            cache[cnt++] = k;
        }
    }
    return (seq_t)cache[n - 1];
}
