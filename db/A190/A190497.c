/*
 * A190497  Positions of 0 in A190496.
 * https://oeis.org/A190497
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190496(m) = 0, where A190496(m) =
 *            floor((3m+2)*sqrt(2)) - 3*floor(m*sqrt(2)) - 2; found by a scan
 *            that tracks both floors incrementally
 * Range:     u8 none, u16 n <= 4, u32 n <= 883, u64 n <= 1000, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t f = 0; /* floor(m*sqrt(2)) at m = 0 */
    seq_t g = 2; /* floor((3m+2)*sqrt(2)) at m = 0 */
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        seq_t ms = (seq_t)m;
        seq_t k = (seq_t)3 * ms + (seq_t)2;
        seq_t t1 = (seq_t)2 * ms * ms;
        seq_t t2 = (seq_t)2 * k * k;
        while ((f + 1) * (f + 1) <= t1)
            f++;
        while ((g + 1) * (g + 1) <= t2)
            g++;
        if (g == (seq_t)3 * f + (seq_t)2)
            count++;
    }
    return (seq_t)m;
}
