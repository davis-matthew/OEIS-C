/*
 * A060059  Row sums of triangle A060058.
 * https://oeis.org/A060059
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{m=0..n} T(n,m), where T(0,0) = 1, T(n,-1) = 0,
 *            T(n,m) = 0 for m > n, and T(n,m) = T(n-1,m) + (n+1-m)^2 *
 *            T(n,m-1) (triangle A060058)
 * Range:     u8 n <= 3, u16 n <= 4, u32 n <= 7, u64 n <= 11, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *r = mem_new(seq_t, (size_t)n + 2);
    r[0] = 1;
    for (idx_t i = 1; i <= n; ++i) {
        /* r[i] is zero from allocation; r[0] stays 1 */
        for (idx_t j = 1; j <= i; ++j) {
            seq_t d = (seq_t)(i + 1 - j);
            r[j] = r[j] + d * d * r[j - 1];
        }
    }
    seq_t s = 0;
    for (idx_t j = 0; j <= n; ++j)
        s += r[j];
    mem_free(r);
    return s;
}
