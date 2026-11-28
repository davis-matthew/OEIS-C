/*
 * A278753  Binary representation of the x-axis, from the left edge to the
 *          origin, of the n-th stage of growth of the two-dimensional
 *          cellular automaton defined by "Rule 65", based on the 5-celled von
 *          Neumann neighborhood.
 * https://oeis.org/A278753
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   even n: n/2+1 ones; odd n: (n-1)/2 ones followed by (n+3)/2 zeros (0 for n = 1)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 10, u64 n <= 20, u128 n <= 38,
 *            big any n
 * Validated: full, pass, 127 terms through n = 126 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* products and sums only (exact mod 2^w in fixed widths) */
static seq_t p10(uint64_t e) { seq_t r = 1; for (uint64_t i = 0; i < e; i++) r *= (seq_t)10; return r; }
static seq_t rep(uint64_t m) { seq_t r = 0; for (uint64_t i = 0; i < m; i++) r = r * (seq_t)10 + (seq_t)1; return r; }  /* 11...1, m ones */

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if ((N & 1) == 0) return rep(N / 2 + 1);
    if (N == 1) return 0;
    return rep((N - 1) / 2) * p10((N + 3) / 2);
}
