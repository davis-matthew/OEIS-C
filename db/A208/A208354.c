/*
 * A208354  Number of compositions of n with at most one even part.
 * https://oeis.org/A208354
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 2a(n-1) + a(n-2) - 2a(n-3) - a(n-4), a(0..3) = 1, 1, 2, 4 (additions: exact mod 2^w)
 * Range:     u8 n <= 10, u16 n <= 20, u32 n <= 42, u64 n <= 87, u128 n <= 177,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t w[4] = {1, 1, 2, 4};
    if (n < 4) return w[n];
    for (idx_t i = 4; i <= n; i++) {
        seq_t t = (seq_t)2 * w[3] + w[2] - (seq_t)2 * w[1] - w[0];
        w[0] = w[1]; w[1] = w[2]; w[2] = w[3]; w[3] = t;
    }
    return w[3];
}
