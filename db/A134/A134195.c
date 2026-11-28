/*
 * A134195  Antidiagonal sums of square array A126885.
 * https://oeis.org/A134195
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{j=0..n} T(j, n+1-j), where T(j,1) = 1 and T(j,k) =
 *            j*T(j,k-1) + k (A126885)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 17, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (idx_t j = 0; j <= n; ++j) {
        idx_t k = n + 1 - j;
        seq_t t = 1;
        for (idx_t i = 2; i <= k; ++i)
            t = (seq_t)j * t + (seq_t)i;
        total += t;
    }
    return total;
}
