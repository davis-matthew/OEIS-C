/*
 * A190685  Positions of 1 in A190683.
 * https://oeis.org/A190685
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A190683, where A190683(k) =
 *            floor((3k+1)*sqrt(3)) - 3*floor(k*sqrt(3)) - 1; found by a
 *            linear scan over k
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <math.h>

static unsigned __int128 A190685_isqrt(unsigned __int128 x)
{
    uint64_t r = (uint64_t)sqrt((double)x);
    unsigned __int128 rr = (unsigned __int128)r * r;
    while (rr > x) { r--; rr = (unsigned __int128)r * r; }
    while ((unsigned __int128)(r + 1) * (r + 1) <= x) r++;
    return r;
}

static int A190685_val(uint64_t k)
{
    unsigned __int128 kk = k;
    unsigned __int128 s2 = A190685_isqrt(3 * kk * kk);
    unsigned __int128 n3 = 3 * kk + 1;
    unsigned __int128 s1 = A190685_isqrt(3 * n3 * n3);
    return (int)(s1 - 3 * s2 - 1);
}

seq_t a(idx_t n)
{
    uint64_t count = 0, k = 0;
    while (count < (uint64_t)n) {
        k++;
        if (A190685_val(k) == 1) count++;
    }
    return (seq_t)k;
}
