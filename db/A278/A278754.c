/*
 * A278754  Binary representation of the x-axis, from the origin to the right
 *          edge, of the n-th stage of growth of the two-dimensional cellular
 *          automaton defined by "Rule 65", based on the 5-celled von Neumann
 *          neighborhood.
 * https://oeis.org/A278754
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = 1, a(1) = 0; even n = 2k: (k+1 ones) then k zeros; odd n = 2k+1: k ones
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 19, u128 n <= 39,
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
    uint64_t k = (uint64_t)n / 2;
    if (n == 0) return 1;
    if (n == 1) return 0;
    if ((n & 1) == 0) return rep(k + 1) * p10(k);
    return rep(k);
}
