/*
 * A282797  Binary representation of the x-axis, from the origin to the right
 *          edge, of the n-th stage of growth of the two-dimensional cellular
 *          automaton defined by "Rule 505", based on the 5-celled von Neumann
 *          neighborhood.
 * https://oeis.org/A282797
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   even n: repunit of n+1 ones; odd n: (10^n - 10)/99 = 1010...10 ((n-1)/2 pairs)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 19, u128 n <= 39,
 *            big any n
 * Validated: full, pass, 127 terms through n = 126 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* products and sums only (exact mod 2^w) */
seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    seq_t r = 0;
    if ((N & 1) == 0) { for (uint64_t i = 0; i <= N; i++) r = r * (seq_t)10 + (seq_t)1; return r; }
    for (uint64_t i = 0; i < (N - 1) / 2; i++) r = r * (seq_t)100 + (seq_t)10;
    return r;
}
