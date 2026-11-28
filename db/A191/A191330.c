/*
 * A191330  Positions of 0 in A191329.
 * https://oeis.org/A191330
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2*k where k is the n-th positive integer with {k*phi} <
 *            1/2, i.e. (k + floor(sqrt(5*k^2))) even (A191330 = 2*A005653);
 *            found by linear search
 * Range:     u8 n <= 4, u16 n <= 57, u32 n <= 72, u64 n <= 72, u128 n <= 72,
 *            big any n
 * Validated: partial, pass, 72 terms through n = 72 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A191330_isqrt(seq_t x)
{
    /* floor(sqrt(x)) by binary search, overflow-safe via division */
    seq_t lo = 0, hi = x;
    if (x < 2) return x;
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
    idx_t count = 0;
    seq_t k = 0;
    while (count < n)
    {
        k++;
        seq_t s = A191330_isqrt((seq_t)5 * k * k);
        if (((k + s) & 1) == 0)
            count++;
    }
    return 2 * k;
}
