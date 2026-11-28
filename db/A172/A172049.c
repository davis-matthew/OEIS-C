/*
 * A172049  Irregular triangle T(n,k) = 2k-1 with A008794(n+2) values in row
 *          n.
 * https://oeis.org/A172049
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy, tabf
 * Formula:   T(n,k) = 2k-1, 1<=k<=floor((n+1)/2)^2 = A008794(n+1); a(n) is
 *            the n-th entry read by rows
 * Range:     u8 n <= 82, u16 n <= 82, u32 n <= 82, u64 n <= 82, u128 n <= 82,
 *            big any n
 * Validated: partial, pass, 82 terms through n = 82 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A172049_cum(unsigned __int128 m)
{
    /* total entries in rows 1..2m */
    return m * (m + 1) * (2 * m + 1) / 3;
}

seq_t a(idx_t n)
{
    unsigned __int128 nn = (unsigned __int128)n;
    unsigned __int128 m = 1;
    while (A172049_cum(m) < nn) m++;
    unsigned __int128 prev = A172049_cum(m - 1);
    unsigned __int128 pos = nn - prev - 1;
    unsigned __int128 len = m * m;
    unsigned __int128 k = pos % len;
    return (seq_t)(2 * k + 1);
}
