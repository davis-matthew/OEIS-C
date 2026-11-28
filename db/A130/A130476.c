/*
 * A130476  Row sums of triangle A130461.
 * https://oeis.org/A130476
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} T(n-1,k) where, with r=n-1-k and c=k, T =
 *            c!/(c-r)! if c >= r, else c! (row sums of triangle A130461)
 * Range:     u8 n <= 9, u16 n <= 14, u32 n <= 14, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 14 terms through n = 14 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    idx_t d = n - 1;
    seq_t sum = 0;
    for (idx_t k = 0; k <= d; ++k) {
        idx_t r = d - k;
        idx_t c = k;
        seq_t term = 1;
        if (c >= r) {
            for (idx_t t = c - r + 1; t <= c; ++t)
                term *= (seq_t)t;
        } else {
            for (idx_t t = 2; t <= c; ++t)
                term *= (seq_t)t;
        }
        sum += term;
    }
    return sum;
}
