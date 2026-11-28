/*
 * A190158  Positions of 2 in A189463.
 * https://oeis.org/A190158
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that floor(3*k*sqrt(5)) - 3*floor(k*sqrt(5))
 *            = 2 (A189463(k)=2); found by scanning k upward
 * Range:     u8 n <= 2, u16 n <= 38, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t count = 0;
    for (idx_t m = 1;; m++)
    {
        seq_t nn = (seq_t)m;
        seq_t s = 5 * nn * nn;
        seq_t lo = 2 * nn, hi = 3 * nn;
        /* r1 = floor(m*sqrt(5)) */
        while (lo < hi)
        {
            seq_t mid = lo + (hi - lo + 1) / 2;
            if (mid * mid <= s)
                lo = mid;
            else
                hi = mid - 1;
        }
        /* floor(3m*sqrt5) = 3*r1 + 2  iff (3*r1+2)^2 <= 45 m^2 = 9 s */
        seq_t t = 3 * lo + 2;
        if (t * t <= 9 * s)
        {
            count++;
            if (count == n)
                return (seq_t)m;
        }
    }
}
