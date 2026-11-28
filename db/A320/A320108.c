/*
 * A320108  a(n) = Product_{d|n, d>1} prime(1+(d mod 8)).
 * https://oeis.org/A320108
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Prod_{d|n, d>1} prime(1 + (d mod 8)) (products only)
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 59, u64 n <= 419,
 *            u128 n <= 3779, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    static const unsigned P[8] = {2, 3, 5, 7, 11, 13, 17, 19};
    uint64_t N = (uint64_t)n;
    seq_t r = 1;
    for (uint64_t d = 2; d <= N; d++) if (N % d == 0) r *= (seq_t)P[d % 8];
    return r;
}
