/*
 * A147524  As a vector, shifts to the left when multiplied by A054521.
 * https://oeis.org/A147524
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(1)=1; for n>=1, a(n+1) = Sum_{k=1..n} [gcd(n,k)=1]*a(k) (row n
 *            of A054521 dotted with a(1..n))
 * Range:     u8 n <= 17, u16 n <= 33, u32 n <= 46, u64 n <= 46, u128 n <= 46,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 46 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static idx_t A147524_gcd(idx_t x, idx_t y)
{
    while (y) { idx_t t = x % y; x = y; y = t; }
    return x;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)1;
    seq_t *v = mem_new(seq_t, (size_t)n + 1);
    v[1] = 1;
    for (idx_t m = 2; m <= n; m++) {
        idx_t r = m - 1;
        seq_t s = 0;
        for (idx_t k = 1; k <= r; k++) {
            if (A147524_gcd(r, k) == 1) s += v[k];
        }
        v[m] = s;
    }
    seq_t res = v[n];
    mem_free(v);
    return res;
}
