/*
 * A280370  Decimal representation of the x-axis, from the origin to the right
 *          edge, of the n-th stage of growth of the two-dimensional cellular
 *          automaton defined by "Rule 259", based on the 5-celled von Neumann
 *          neighborhood.
 * https://oeis.org/A280370
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = 1, a(1) = 2; even n: 3 * 2^(n-1); odd n >= 3: 2^(n-2) - 1
 * Range:     u8 n <= 7, u16 n <= 15, u32 n <= 31, u64 n <= 63, u128 n <= 126,
 *            big any n
 * Validated: full, pass, 127 terms through n = 126 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N == 0) return 1;
    if (N == 1) return 2;
    seq_t p = 1;
    for (uint64_t i = 0; i < ((N & 1) ? N - 2 : N - 1); i++) p *= (seq_t)2;
    return (N & 1) ? p - (seq_t)1 : (seq_t)3 * p;
}
