/*
 * A188471  Positions of 0 in A188470.
 * https://oeis.org/A188471
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 5; for n >= 2, a(n) = A101870(n-1) = 3*(n-1) +
 *            5*ceil((n-1)*(1+sqrt(5))/2)
 * Range:     u8 n <= 8, u16 n <= 72, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A188471_isqrt(seq_t v)
{
    if (v < 2) return v;
    seq_t x = v / 2 + 1;
    seq_t y = (x + v / x) / 2;
    while (y < x) {
        x = y;
        y = (x + v / x) / 2;
    }
    return x;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)5;
    seq_t m = (seq_t)(n - 1);
    seq_t s = A188471_isqrt(m * m * 5);      /* floor(m*sqrt(5)) */
    seq_t fl = (m + s) / 2;                  /* floor(m*phi) */
    return m * 3 + (fl + 1) * 5;
}
