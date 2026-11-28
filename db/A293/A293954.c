/*
 * A293954  First differences of A055612.
 * https://oeis.org/A293954
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, changed
 * Formula:   a(n) = A055612(n+1) - A055612(n), where A055612(n) =
 *            Product_{m=1..n} (binomial(n,m)+1)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 9, u128 n <= 13,
 *            big any n
 * Validated: full, pass, 69 terms through n = 68 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A055612_a(idx_t n)
{
    if (n == 0)
        return 1;

    seq_t result = 1;
    seq_t binom = 1;

    for (idx_t m = 1; m <= n; ++m) {
        seq_t numerator = (seq_t)(n - m + 1);
        seq_t denominator = (seq_t)m;
        binom = binom * numerator / denominator;
        result = result * (binom + 1);
    }

    return result;
}

seq_t a(idx_t n)
{
    return A055612_a(n + 1) - A055612_a(n);
}
