/*
 * A147609  a(n) = A000290(n-1) - A065893(n).
 * https://oeis.org/A147609
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n-1)^2 - (n^2 - pi(n^2) - 1) = pi(n^2) - 2n + 2
 * Range:     u8 n <= 48, u16 n <= 51, u32 n <= 51, u64 n <= 51, u128 n <= 51,
 *            big any n
 * Validated: partial, pass, 51 terms through n = 51 (2026-11-21)
 * Helpers:   prime_pi
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include "../utils/prime_pi.h"

seq_t a(idx_t n)
{
    idx_t sq = n * n;
    seq_t pi = prime_pi(sq);
    return pi + (seq_t)2 - (seq_t)2 * (seq_t)n;
}
