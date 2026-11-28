/*
 * A059650  First differences of A059649.
 * https://oeis.org/A059650
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A059649(n+1) - A059649(n); computed by a single linear
 *            scan for the k with (2k-1)^2 >= 2*floor(sqrt(2)k)^2
 * Range:     u8 n <= 36, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    seq_t cnt = 0;
    seq_t k = 0;
    seq_t m = 0;
    seq_t prev = 0;
    while (1)
    {
        k++;
        m++;
        if ((m + 1) * (m + 1) <= (seq_t)2 * k * k)
            m++;
        seq_t t = (k << 1) - 1;
        if (t * t >= (seq_t)2 * m * m)
        {
            cnt++;
            if (cnt == target)
                prev = k;
            else if (cnt == target + 1)
                return k - prev;
        }
    }
}
