/*
 * A049833  a(n) = T(2n-1,n) + T(2n,n+1) + ... + T(3n-3,2n-2) = sum over a
 *          period of n-th diagonal of array T given by A049828.
 * https://oeis.org/A049833
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n-2} T(2n-1+i, n+i), T(n,k) = sum of remainders
 *            in Euclid's algorithm on (n,k) (A049828); a(1)=0
 * Range:     u8 n <= 13, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A049833_rem_sum(idx_t x, idx_t y)
{
    seq_t sum = 0;
    while (y) {
        idx_t r = x % y;
        sum += (seq_t)r;
        x = y;
        y = r;
    }
    return sum;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    if (n < 2)
        return total;
    for (idx_t i = 0; i + 2 <= n; i++) {
        total += A049833_rem_sum(2 * n - 1 + i, n + i);
    }
    return total;
}
