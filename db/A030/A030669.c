/*
 * A030669  Cube root of A030668.
 * https://oeis.org/A030669
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, look
 * Formula:   a(n) = k, where k^3 = A030668(n) is the smallest cube > n with
 *            decimal prefix n; found by searching the number of appended
 *            digits t = 1, 2,
 * Range:     u8 none, u16 n <= 10, u32 n <= 214, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A030669_cube(seq_t x)
{
    return x * x * x;
}

/* floor cube root by binary search */
static seq_t A030669_fcr(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (A030669_cube(hi) <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        if (A030669_cube(mid) <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

seq_t a(idx_t n)
{
    seq_t sn = (seq_t)n;
    seq_t p = 1;
    for (;;)
    {
        p *= 10;
        seq_t low = sn * p;
        seq_t high = low + p - 1;
        seq_t r = A030669_fcr(low);
        if (A030669_cube(r) < low)
            r += 1;
        if (A030669_cube(r) <= high)
            return r;
    }
}
