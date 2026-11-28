/*
 * A365369  A365368/5, except when A365368(n) = -1, then a(n) = -1.
 * https://oeis.org/A365369
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A365368(n)/5, or -1 if A365368(n) = -1. A365368(n) is the
 *            first integer > n reached by x -> (5/3)*round(x) from x = n.
 *            Computed by direct iteration
 * Range:     u8 n <= 4, u16 n <= 65, u32 n <= 65, u64 n <= 65, u128 n <= 65,
 *            big any n
 * Validated: partial, pass, 65 terms through n = 65 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t m = (seq_t)n;

    /* If m is divisible by 3, then 5m/3 is an integer, and A365368 = 5*(m/3). */
    while (1)
    {
        if ((m % 3) == 0)
            return m / 3;
        /* m_next = round(5m/3) = (5m+1)/3 truncated */
        m = (m * 5 + 1) / 3;
    }
    return (seq_t)-1;
}
