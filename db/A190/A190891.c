/*
 * A190891  Positions of 4 in A190886.
 * https://oeis.org/A190891
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor(5*m*sqrt(5)) - 5*floor(m*sqrt(5))
 *            = 4 (i.e. {m*sqrt(5)} >= 0.8); found by a linear search using
 *            incremental integer square roots
 * Range:     u8 none, u16 n <= 4, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t s = 0, t = 0;
    idx_t cnt = 0;
    idx_t m = 0;
    for (;;)
    {
        m++;
        seq_t mm = (seq_t)m;
        seq_t nn = mm * mm;
        seq_t n5 = 5 * nn;
        seq_t n125 = 125 * nn;
        while ((s + 1) * (s + 1) <= n5)
            s++;
        while ((t + 1) * (t + 1) <= n125)
            t++;
        if (t - 5 * s == 4)
        {
            cnt++;
            if (cnt == n)
                return mm;
        }
    }
}
