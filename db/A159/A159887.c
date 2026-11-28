/*
 * A159887  Trajectory of 29 under repeated application of the map n ->
 *          A102370(n).
 * https://oeis.org/A159887
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 29, a(n+1) = A102370(a(n)), where A102370(m) = m +
 *            Sum_{k>=1, m+k == 0 (mod 2^k)} 2^k
 * Range:     u8 n <= 16, u16 n <= 55, u32 n <= 55, u64 n <= 55, u128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A159887_step(seq_t m)
{
    seq_t result = m;
    for (unsigned k = 1; k < 120; ++k)
    {
        seq_t p = ((seq_t)1) << k;
        seq_t s = m + (seq_t)k;
        if (p == 0 || p > s)
            break;
        if (s % p == 0)
            result += p;
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t v = 29;
    for (idx_t i = 1; i < n; ++i)
        v = A159887_step(v);
    return v;
}
