/*
 * A191707  Dispersion of A016873, (numbers >1 and congruent to 1, 2, 3, or 4
 *          mod 5), by antidiagonals.
 * https://oeis.org/A191707
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(i,j) = s^(j-1)(r_i), with s(m) = m + 1 + floor(m/4), r_1 = 1,
 *            r_i = 5*(i-1) for i > 1; a(n) reads T by antidiagonals (T(1,k),
 *            T(2,k-1), ..., T(k,1))
 * Range:     u8 n <= 124, u16 n <= 824, u32 n <= 4098, u64 n <= 5050,
 *            u128 n <= 5050, big any n
 * Validated: full, pass, 5050 terms through n = 5050 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A191707_step(seq_t m)
{
    return m + 1 + m / 4;
}

seq_t a(idx_t n)
{
    idx_t k = 1;
    idx_t t = n;
    while (t > k) {
        t -= k;
        k++;
    }
    /* row i = t, column j = k - t + 1 */
    idx_t i = t;
    idx_t j = k - t + 1;
    seq_t x;
    if (i == 1)
        x = 1;
    else
        x = (seq_t)(i - 1) * 5;
    idx_t c;
    for (c = 1; c < j; c++)
        x = A191707_step(x);
    return x;
}
