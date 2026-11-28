/*
 * A194104  Natural interspersion of A194102; a rectangular array, by
 *          antidiagonals.
 * https://oeis.org/A194104
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(r,c) read by antidiagonals (r=i, c=d+1-i), where T(r,c)
 *            = A194102(k0+c-1) + r - 1 and k0 = max(1, ceil(r/sqrt(2)) - 1),
 *            the first block of the natural fractal sequence of A194102 that
 *            contains r
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#define A194104_NUM_SQRT2 1414213562373095048ULL
#define A194104_DEN       1000000000000000000ULL

static seq_t A194102_a(idx_t n)
{
    seq_t sum = 0;
    for (idx_t j = 1; j <= n; ++j)
    {
        seq_t term = (seq_t)((unsigned __int128)j * A194104_NUM_SQRT2 / A194104_DEN);
        sum += term;
    }
    return sum;
}

seq_t a(idx_t n)
{
    /* find diagonal d: d(d-1)/2 < n <= d(d+1)/2 */
    idx_t d = (idx_t)(sqrt(2.0 * (double)n));
    if (d < 1) d = 1;
    while (d > 1 && (unsigned __int128)d * (d - 1) / 2 >= n) d--;
    while ((unsigned __int128)d * (d + 1) / 2 < n) d++;
    idx_t i = n - (idx_t)((unsigned __int128)d * (d - 1) / 2);
    idx_t r = i;
    idx_t c = d + 1 - i;

    /* m = smallest m with 2*m^2 >= r^2 */
    unsigned __int128 r2 = (unsigned __int128)r * r;
    idx_t m = (idx_t)((double)r / 1.4142135623730951);
    if (m < 1) m = 1;
    while (2 * (unsigned __int128)m * m < r2) m++;
    while (m > 1 && 2 * (unsigned __int128)(m - 1) * (m - 1) >= r2) m--;

    idx_t k0 = (m >= 2) ? m - 1 : 1;
    idx_t k = k0 + c - 1;
    return A194102_a(k) + (seq_t)(r - 1);
}
