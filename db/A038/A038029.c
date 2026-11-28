/*
 * A038029  Incrementally largest values of A038025.
 * https://oeis.org/A038029
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record (strictly increasing value) of A038025;
 *            computed by search over m = 1, 2,
 * Range:     u8 n <= 39, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 54 (2026-11-21)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

static uint64_t A038029_gcd(uint64_t x, uint64_t y)
{
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

/* A038025(m): k coprime to m maximizing the smallest prime = k mod m */
static uint64_t A038029_winner(uint64_t m)
{
    uint64_t bestP = 0, bestK = 0;
    for (uint64_t k = 1; k <= m; ++k) {
        if (A038029_gcd(m, k) != 1) continue;
        uint64_t p = k;
        while (!is_prime_u64(p)) p += m;
        if (p > bestP || (p == bestP && k > bestK)) { bestP = p; bestK = k; }
    }
    return bestK;
}

seq_t a(idx_t n)
{
    static uint64_t *rec = NULL;
    static size_t cnt = 0, cap = 0;
    static uint64_t next_m = 1;
    static uint64_t cur_max = 0;

    if (n == 0) return 0;
    while (cnt < (size_t)n) {
        uint64_t w = A038029_winner(next_m++);
        if (w > cur_max) {
            cur_max = w;
            if (cnt == cap) {
                cap = cap ? cap * 2 : 64;
                rec = (uint64_t *)realloc(rec, cap * sizeof(uint64_t));
                if (!rec) abort();
            }
            rec[cnt++] = w;
        }
    }
    return (seq_t)rec[n - 1];
}
