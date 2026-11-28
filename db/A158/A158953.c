/*
 * A158953  Trajectory of 12 under repeated application of the map n ->
 *          A102370(n).
 * https://oeis.org/A158953
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 12, a(n+1) = A102370(a(n)), where A102370(m) = m +
 *            Sum_{k>=1, m+k == 0 (mod 2^k)} 2^k
 * Range:     u8 n <= 16, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 53 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A102370_a(seq_t m)
{
    seq_t result = m;
    seq_t pw = 1;
    for (unsigned k = 1; k < 200; ++k)
    {
        pw = pw * 2;
        if (pw == 0) break;                 /* overflow in fixed-width seq_t */
        seq_t s = m + (seq_t)k;
        if (pw > s) break;                  /* 2^k > m+k: no further hits */
        if ((s % pw) == 0)
            result += pw;
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t x = 12;
    for (idx_t i = 1; i < n; ++i)
        x = A102370_a(x);
    return x;
}
