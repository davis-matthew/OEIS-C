/*
 * A191380  Positions of 0 in A191340.
 * https://oeis.org/A191380
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A191340(k) = 0, i.e. floor(k*sqrt5) even
 *            and floor((5k+floor(k*sqrt5))/4) even; found by linear scan
 * Range:     u8 none, u16 n <= 30, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A191380_zero_scan(idx_t n)
{
    seq_t m = 0, sq = 0;
    idx_t count = 0;
    while (count < n)
    {
        m++;
        seq_t x = (seq_t)5 * m * m;
        seq_t s = sq + 2;
        while (s * s > x)
            s--;
        while ((s + 1) * (s + 1) <= x)
            s++;
        sq = s;
        seq_t t = ((seq_t)5 * m + sq) / 4;
        if (((sq & 1) == 0) && ((t & 1) == 0))
            count++;
    }
    return m;
}

seq_t a(idx_t n)
{
    return A191380_zero_scan(n);
}
