/*
 * A287130  Binary representation of the diagonal from the origin to the
 *          corner of the n-th stage of growth of the two-dimensional cellular
 *          automaton defined by "Rule 245", based on the 5-celled von Neumann
 *          neighborhood.
 * https://oeis.org/A287130
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(0) = a(1) = 1, a(2) = 0; even n >= 4: 11 * 10^(n-1); odd n <= 5: repunit(n);
 *            odd n >= 7: (10^n - 10)/90 = repunit(n-1)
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
static seq_t rep(uint64_t m) { seq_t r = 0; for (uint64_t i = 0; i < m; i++) r = r * (seq_t)10 + (seq_t)1; return r; }  /* m ones */

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N <= 1) return 1;
    if (N == 2) return 0;
    if ((N & 1) == 0) return (seq_t)11 * p10(N - 1);
    return N <= 5 ? rep(N) : rep(N - 1);
}
