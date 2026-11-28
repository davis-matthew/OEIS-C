/*
 * A190709  Positions of 4 in A190704.
 * https://oeis.org/A190709
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m with floor((4m+2)*sqrt(3)) - 4*floor(m*sqrt(3)) -
 *            3 = 4 (A190704(m) = 4); computed by scan
 * Range:     u8 none, u16 n <= 5, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190709_floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static int A190709_is4(idx_t m)
{
    seq_t s = (seq_t)m;
    seq_t fn = A190709_floor_sqrt((seq_t)3 * s * s);
    seq_t t = (seq_t)4 * s + (seq_t)2;
    seq_t ft = A190709_floor_sqrt((seq_t)3 * t * t);
    return (ft - (seq_t)4 * fn - (seq_t)3) == (seq_t)4;
}

seq_t a(idx_t n)
{
    static idx_t last_n = 0, last_m = 0;
    idx_t cnt, m;
    if (last_n != 0 && last_n <= n)
    {
        cnt = last_n;
        m = last_m;
    }
    else
    {
        cnt = 0;
        m = 0;
    }
    while (cnt < n)
    {
        m++;
        if (A190709_is4(m))
            cnt++;
    }
    last_n = n;
    last_m = m;
    return (seq_t)m;
}
