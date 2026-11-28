/*
 * A049832  a(n) = T(n,n) + T(n + 1,n) + ... + T(2n-1,n) = sum over a period
 *          of n-th column of array T given by A049828.
 * https://oeis.org/A049832
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=n..2n-1} T(m,n), T(m,k) = sum of remainders in the
 *            Euclidean algorithm on (m,k) (A049828)
 * Range:     u8 n <= 18, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A049832_rem_sum(seq_t x, seq_t y)
{
    seq_t sum = 0;
    while (y) {
        seq_t r = x % y;
        sum += r;
        x = y;
        y = r;
    }
    return sum;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    seq_t N = (seq_t)n;
    for (seq_t m = N; m < 2 * N; ++m)
        total += A049832_rem_sum(m, N);
    return total;
}
