/*
 * A082156  Dispersion of the complement of row 1 of A056536.
 * https://oeis.org/A082156
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = k*(k+r-1) + floor(r^2/4) + 1 - r, where n is read by
 *            antidiagonals: d = least integer with d(d+1)/2 >= n, r = n -
 *            d(d-1)/2 (row), k = d+1-r (column)
 * Range:     u8 n <= 70, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 70 (2026-11-21)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t d = isqrt((idx_t)2 * n);
    if (d < 1) d = 1;
    while (d > 1 && (unsigned __int128)(d - 1) * d / 2 >= n) d--;
    while ((unsigned __int128)d * (d + 1) / 2 < n) d++;
    idx_t i = n - (idx_t)((unsigned __int128)d * (d - 1) / 2);
    seq_t r = (seq_t)i;
    seq_t k = (seq_t)d + 1 - r;
    return k * (k + r - 1) + (r * r / 4 + 1) - r;
}
