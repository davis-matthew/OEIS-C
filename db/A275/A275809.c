/*
 * A275809  Indices of zeros in A275808.
 * https://oeis.org/A275809
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th (0-based) k >= 0 such that A275808(k) = 0, where
 *            A275808(0) = 0 and A275808(k) = A275736(k) XOR
 *            A275808(A257684(k)). Computed by an incremental search with a
 *            cache
 * Range:     u8 n <= 15, u16 n <= 1384, u32 n <= 1384, u64 n <= 1384,
 *            u128 n <= 1384, big any n
 * Validated: full, pass, 1385 terms through n = 1384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static int A275809_is_zero(idx_t n)
{
    idx_t fact[21];
    fact[0] = 1;
    for (int i = 1; i <= 20; ++i) fact[i] = fact[i - 1] * (idx_t)i;

    uint64_t res = 0;
    idx_t m = n;
    while (m > 0) {
        unsigned d[24];
        int len = 0;
        idx_t t = m;
        for (idx_t div = 2; t > 0; ++div) {
            d[len++] = (unsigned)(t % div);
            t /= div;
        }
        for (int i = 0; i < len; ++i) {
            if (d[i] == 1) res ^= ((uint64_t)1 << i);
        }
        idx_t next = 0;
        for (int i = 1; i < len; ++i) {
            unsigned e = d[i] > 0 ? d[i] - 1 : 0;
            next += (idx_t)e * fact[i];
        }
        m = next;
    }
    return res == 0;
}

seq_t a(idx_t n)
{
    static idx_t *cache = NULL;
    static size_t count = 0, cap = 0;
    static idx_t next_scan = 0;

    while ((idx_t)count <= n) {
        if (count == cap) {
            size_t nc = cap ? cap * 2 : 256;
            idx_t *tmp = (idx_t *)realloc(cache, nc * sizeof(idx_t));
            if (!tmp) return (seq_t)0;
            cache = tmp;
            cap = nc;
        }
        while (!A275809_is_zero(next_scan)) ++next_scan;
        cache[count++] = next_scan;
        ++next_scan;
    }
    return (seq_t)cache[n];
}
