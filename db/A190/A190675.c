/*
 * A190675  Positions of 2 in A190672.
 * https://oeis.org/A190675
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor((2m+1)*sqrt(3)) -
 *            2*floor(m*sqrt(3)) - 1 = 2 (A190672(m) = 2); found by direct
 *            search
 * Range:     u8 n <= 76, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 76 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

static uint64_t A190675_fsqrt3(unsigned __int128 x)
{
    uint64_t r = (uint64_t)sqrt((double)x);
    while ((unsigned __int128)r * r > x) r--;
    while ((unsigned __int128)(r + 1) * (r + 1) <= x) r++;
    return r;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        unsigned __int128 mm = m;
        uint64_t s1 = A190675_fsqrt3((unsigned __int128)3 * mm * mm);
        unsigned __int128 t = 2 * mm + 1;
        uint64_t s2 = A190675_fsqrt3((unsigned __int128)3 * t * t);
        if (s2 - 2 * s1 - 1 == 2)
            count++;
    }
    return (seq_t)m;
}
