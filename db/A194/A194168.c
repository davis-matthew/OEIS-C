/*
 * A194168  Partial sums of A194167.
 * https://oeis.org/A194168
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{j=1..n} A194167(j), where A194167(j) =
 *            floor(sqrt(5)*j*(j+1)/4) - Sum_{k=1..j}
 *            floor(floor(sqrt(5)*k)/2)
 * Range:     u8 n <= 3, u16 n <= 14, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include "../utils/isqrt_seq.h"

seq_t a(idx_t n)
{
    seq_t total = 0;
    seq_t S = 0;
    for (idx_t j = 1; j <= n; ++j) {
        seq_t J = (seq_t)j;
        S += isqrt_seq((seq_t)5 * J * J) / 2;
        seq_t T = J * (J + 1) / 2;
        seq_t part1 = isqrt_seq((seq_t)5 * T * T) / 2;
        total += part1 - S;
    }
    return total;
}
