/*
 * A190203  Positions of 1 in A190201; complement of A190202.
 * https://oeis.org/A190203
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A190201, where A190201(k) =
 *            floor(k*(u+v)) - floor(k*u) - floor(k*v), u = sqrt(5), v =
 *            1/sqrt(5); computed by exact integer sqrt scan
 * Range:     u8 n <= 127, u16 n <= 5550, u32 n <= 5550, u64 n <= 5550,
 *            u128 n <= 5550, big any n
 * Validated: full, pass, 5550 terms through n = 5550 (2026-11-26)
 * Helpers:   isqrt
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt.h"

static unsigned __int128 A190203_isq(unsigned __int128 x)
{
    unsigned __int128 lo = 0, hi = 1;
    while (hi * hi <= x) hi <<= 1;
    while (lo + 1 < hi) {
        unsigned __int128 mid = lo + (hi - lo) / 2;
        if (mid * mid <= x) lo = mid; else hi = mid;
    }
    return lo;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 0;
    while (count < n) {
        k++;
        unsigned __int128 kk = (unsigned __int128)k * k;
        unsigned __int128 f1 = A190203_isq(5 * kk);        /* floor(k*sqrt5) */
        unsigned __int128 f2 = A190203_isq(kk / 5);        /* floor(k/sqrt5) */
        unsigned __int128 f3 = A190203_isq(36 * kk / 5);   /* floor(6k/sqrt5) */
        if (f3 - f1 - f2 == 1) count++;
    }
    return (seq_t)k;
}
