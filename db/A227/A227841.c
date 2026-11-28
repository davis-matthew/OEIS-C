/*
 * A227841  Partial sums of A014817.
 * https://oeis.org/A227841
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{m=1..n} A014817(m), where A014817(m) = Sum_{k=1..m}
 *            floor(k^2/m)
 * Range:     u8 n <= 12, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A014817_a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t k = 1; k <= n; ++k) {
        seq_t sq = (seq_t)k * (seq_t)k;
        seq_t val = sq / (seq_t)n;
        sum += val;
    }
    return sum;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (idx_t m = 1; m <= n; ++m) {
        total += A014817_a(m);
    }
    return total;
}
