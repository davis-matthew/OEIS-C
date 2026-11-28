/*
 * A265359  Spiralwise distance to the nearest inner neighbor in Ulam-style
 *          square-spirals using zero-based indexing: a(0) = 0, for n >= 1,
 *          a(n) = n - A265409(n).
 * https://oeis.org/A265359
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0)=0; for n>=1, a(n) = n - A265409(n); equivalently a(n)=n for
 *            n<=7 and a(n) = 7 + #{m in 8..n : m or m-1 is a quarter-square
 *            floor(k^2/4)} for n>=8 (counted by loop over k)
 * Range:     u8 n <= 4224, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A265359_cntq(idx_t x)
{
    /* number of quarter-squares floor(k^2/4) >= 9 (k >= 6) that are <= x */
    idx_t c = 0;
    for (idx_t k = 6; (k * k) / 4 <= x; ++k) ++c;
    return c;
}

seq_t a(idx_t n)
{
    if (n <= 7) return (seq_t)n;
    idx_t c = A265359_cntq(n) + A265359_cntq(n - 1);
    return (seq_t)7 + (seq_t)c;
}
