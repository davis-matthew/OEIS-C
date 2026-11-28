/*
 * A349020  Modified e-perfect numbers (A349019) that are not squarefree.
 * https://oeis.org/A349020
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- a(n) is the n-th non-squarefree k such that A348963(k)
 *            divides k, where A348963 is multiplicative with A348963(p^e) =
 *            Sum_{d|e} p^(e-d)
 * Range:     u8 n <= 14, u16 n <= 3314, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

static bool A349020_ok(uint64_t k) {
    uint64_t m = k;
    uint64_t f = 1;
    bool nsf = false;
    for (uint64_t p = 2; p * p <= m; p += (p == 2 ? 1 : 2)) {
        if (m % p) continue;
        unsigned e = 0;
        while (m % p == 0) { m /= p; e++; }
        if (e >= 2) nsf = true;
        uint64_t s = 0;
        for (unsigned d = 1; d <= e; d++) {
            if (e % d == 0) {
                uint64_t t = 1;
                for (unsigned i = 0; i < e - d; i++) t *= p;
                s += t;
            }
        }
        f *= s;
    }
    /* remaining m is a prime with exponent 1: factor contributes 1 */
    if (!nsf) return false;
    return k % f == 0;
}

seq_t a(idx_t n) {
    static uint64_t *cache = 0;
    static idx_t cache_size = 0;
    static idx_t cache_cap = 0;

    if (n > cache_size) {
        if (n > cache_cap) {
            idx_t newcap = cache_cap ? cache_cap : 64;
            while (newcap < n) newcap *= 2;
            cache = (uint64_t *)realloc(cache, (size_t)newcap * sizeof(uint64_t));
            cache_cap = newcap;
        }
        uint64_t k = cache_size ? cache[cache_size - 1] : 0;
        for (idx_t i = cache_size; i < n; i++) {
            do { k++; } while (!A349020_ok(k));
            cache[i] = k;
        }
        cache_size = n;
    }
    return (seq_t)cache[n - 1];
}
