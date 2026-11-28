/*
 * A190673  Positions of 0 in A190672.
 * https://oeis.org/A190673
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m>=1 with A190672(m)=0, i.e. floor((2m+1)*sqrt(3)) =
 *            2*floor(m*sqrt(3)) + 1; found by a linear search
 * Range:     u8 n <= 34, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static unsigned __int128 A190673_isqrt(unsigned __int128 x)
{
    unsigned __int128 r = (unsigned __int128)sqrt((double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        m++;
        unsigned __int128 mm = m;
        unsigned __int128 s1 = A190673_isqrt(3 * mm * mm);
        unsigned __int128 k = 2 * mm + 1;
        unsigned __int128 s2 = A190673_isqrt(3 * k * k);
        if (s2 == 2 * s1 + 1)
            count++;
    }
    return (seq_t)m;
}
