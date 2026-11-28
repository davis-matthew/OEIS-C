/*
 * A188069  Positions of 0 in A188068; complement of A188070.
 * https://oeis.org/A188069
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor((n-1)*(2+sqrt(3))) + 1 = 2*(n-1) +
 *            floor(sqrt(3*(n-1)^2)) + 1
 * Range:     u8 n <= 10, u16 n <= 78, u32 n <= 78, u64 n <= 78, u128 n <= 78,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 78 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A188069_isqrt(seq_t x)
{
    seq_t lo = 0, hi = x / 2 + 1; /* sqrt(x) <= x/2+1 for x >= 0 */
    if (hi > (seq_t)4294967296ULL * 4294967296ULL - 1 && 0) hi = hi;
    while (lo < hi)
    {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (mid <= x / mid)
            lo = mid;
        else
            hi = mid - 1;
    }
    return lo;
}

seq_t a(idx_t n)
{
    seq_t k = (seq_t)n - 1;
    if (k == 0)
        return 1;
    seq_t s = A188069_isqrt((seq_t)3 * k * k);
    return (seq_t)2 * k + s + 1;
}
