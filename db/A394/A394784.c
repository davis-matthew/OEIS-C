/*
 * A394784  Row sums of A394783.
 * https://oeis.org/A394784
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} n^(k-1)*(k-1)!
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 7, u64 n <= 11, u128 n <= 17,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    seq_t term = 1;
    seq_t sum = 1;
    for (idx_t j = 1; j < n; ++j) {
        term = term * (seq_t)n * (seq_t)j;
        sum += term;
    }
    return sum;
}
