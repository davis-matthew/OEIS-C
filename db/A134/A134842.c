/*
 * A134842  Triangle, n-th row = first n terms of n-th row of an array formed
 *          by A054525 * A051731(transform).
 * https://oeis.org/A134842
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(r,k) = Sum_{d | gcd(r,k)} mu(r/d), 1<=k<=r, read by rows;
 *            a(n)=T(r,k) with r(r-1)/2 < n <= r(r+1)/2, k = n - r(r-1)/2
 * Range:     i8 n <= 55, i16 n <= 55, i32 n <= 55, i64 n <= 55, i128 n <= 55,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 55 (2026-11-21)
 * Helpers:   mobius
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mobius.h"

seq_t a(idx_t n)
{
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        unsigned __int128 t = (unsigned __int128)mid * (mid + 1) / 2;
        if (t >= n) hi = mid; else lo = mid + 1;
    }
    idx_t r = lo;
    idx_t k = n - (idx_t)((unsigned __int128)r * (r - 1) / 2);
    idx_t x = r, y = k;
    while (y) { idx_t t = x % y; x = y; y = t; }
    idx_t g = x;
    seq_t s = 0;
    for (idx_t d = 1; d <= g / d; ++d) {
        if (g % d == 0) {
            s += mobius(r / d);
            idx_t e = g / d;
            if (e != d) s += mobius(r / e);
        }
    }
    return s;
}
