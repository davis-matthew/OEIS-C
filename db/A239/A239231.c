/*
 * A239231  Heyawake numbers: maximum number of painted cells in an n X n
 *          grid, such that no two painted cells are orthogonally adjacent and
 *          the unpainted cells form a contiguous area.
 * https://oeis.org/A239231
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = floor(n^2/3) for n even, ceiling(n^2/3) for n odd, n != 3;
 *            a(3) = 4
 * Range:     u8 n <= 15, u16 n <= 255, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-22)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* a(n) = floor(n^2/3) for even n, ceiling(n^2/3) for odd n other than 3,
   a(3) = 4 (Lavrov, Sirgedas; see the entry). The old code's formula was
   off by one for odd n = 13, 17, 23, ... */
seq_t a(idx_t n)
{
    seq_t m = (seq_t)n, s = m * m;
    if (n == 3) return (seq_t)4;
    if (n % 2 == 0) return s / 3;
    return (s + 2) / 3;
}
