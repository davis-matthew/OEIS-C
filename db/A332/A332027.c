/*
 * A332027  Savannah problem: number of distinct possible populations after n
 *          weeks, allowing populations after the empty set.
 * https://oeis.org/A332027
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A060432(n) + A002024(n) + n, where R = A002024(n) =
 *            round(sqrt(2n)) and A060432(n) = ((6n+1)*R - R^3)/6
 * Range:     u8 n <= 12, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A332027_isqrt(idx_t v)
{
    idx_t low = 0;
    idx_t high = v;
    while (low <= high)
    {
        idx_t mid = low + ((high - low) >> 1);
        if (mid != 0 && mid > v / mid)
            high = mid - 1;
        else
            low = mid + 1;
    }
    return high;
}

seq_t a(idx_t n)
{
    idx_t two_n = 2 * n;
    idx_t sq = A332027_isqrt(two_n);
    idx_t rem = two_n - sq * sq;
    idx_t inc = (rem >= sq + 1) ? 1 : 0;
    seq_t R = (seq_t)(sq + inc);   /* A002024(n) */

    seq_t nn = (seq_t)n;
    seq_t numer = (6 * nn + 1) * R - R * R * R;
    seq_t partial = numer / 6;     /* A060432(n) */

    return partial + R + nn;
}
