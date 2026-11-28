/*
 * A259431  Inverse of permutation in A183209.
 * https://oeis.org/A259431
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = index k with A183209(k) = n. With a(1) = 1: a(n) =
 *            2*a((n+1)/3) if n == 2 (mod 3); a(n) = 2*a(j) - 1 if n == 0 (mod
 *            3), j = 2n/3; a(n) = 2*a(j) - 1 if n == 1 (mod 3) and n > 1, j =
 *            (2n+1)/3
 * Range:     u8 n <= 41, u16 n <= 1065, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

static seq_t A259431_inv(seq_t m)
{
    if (m <= 1)
        return (seq_t)1;
    seq_t r = m % 3;
    if (r == 2)
        return (seq_t)2 * A259431_inv((m + 1) / 3);
    if (r == 0)
        return (seq_t)2 * A259431_inv((seq_t)2 * (m / 3)) - (seq_t)1;
    /* r == 1 */
    return (seq_t)2 * A259431_inv(((seq_t)2 * m + 1) / 3) - (seq_t)1;
}

seq_t a(idx_t n)
{
    return A259431_inv((seq_t)n);
}
