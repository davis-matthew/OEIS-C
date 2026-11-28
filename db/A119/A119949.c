/*
 * A119949  Row sums of (numerator) triangle A119947.
 * https://oeis.org/A119949
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = sum_{j=1..n} numerator( (1/n) * sum_{k=j..n} 1/k ), n >=
 *            1 (row sums of A119947)
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 18, u64 n <= 24, u128 n <= 24,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 24 (2026-11-21)
 * Helpers:   gcd
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/gcd.h"

seq_t a(idx_t n)
{
    if (n < 1) return 0;

    /* L = lcm(1..n) */
    seq_t L = 1;
    for (idx_t k = 2; k <= n; ++k) {
        seq_t g = gcd(L, (seq_t)k);
        L = L / g * (seq_t)k;
    }

    seq_t D = L * (seq_t)n;   /* common denominator for r(n,j) */
    seq_t N = 0;              /* sum_{k=j..n} L/k */
    seq_t total = 0;

    for (idx_t j = n; j >= 1; --j) {
        N += L / (seq_t)j;
        seq_t g = gcd(N, D);
        total += N / g;
    }
    return total;
}
