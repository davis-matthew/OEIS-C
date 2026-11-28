/*
 * A176708  Partial sums of A094820.
 * https://oeis.org/A176708
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=1..n} A094820(k) = Sum_{d=1..floor(sqrt(n))}
 *            Sum_{e=d..floor(n/d)} (n+1-d*e)
 * Range:     u8 n <= 17, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t total = 0;
    if (n == 0) return 0;
    for (idx_t d = 1; d <= n / d; ++d) {
        idx_t E = n / d;
        seq_t cnt = (seq_t)E - (seq_t)d + 1;
        seq_t sumE = ((seq_t)E * ((seq_t)E + 1) - (seq_t)d * ((seq_t)d - 1)) / 2;
        total += ((seq_t)n + 1) * cnt - (seq_t)d * sumE;
    }
    return total;
}
