/*
 * A049830  a(n) = Sum_{k=1..n, m=1..k} T(m,k); array T as in A049828.
 * https://oeis.org/A049830
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} Sum_{m=1..k} T(m,k), where T(k,m) is the sum
 *            of the remainders in the Euclidean algorithm on (k,m) (A049828)
 * Range:     u8 n <= 15, u16 n <= 44, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A049828_sum_rem(uint64_t x, uint64_t y)
{
    uint64_t s = 0;
    while (y) {
        uint64_t r = x % y;
        s += r;
        x = y;
        y = r;
    }
    return s;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (idx_t k = 1; k <= n; k++) {
        uint64_t row = 0;
        for (idx_t m = 1; m <= k; m++)
            row += A049828_sum_rem((uint64_t)k, (uint64_t)m);
        total += (seq_t)row;
    }
    return total;
}
