/*
 * A134840  Triangle, antidiagonals of an array formed by A051731 *
 *          A126988(transform).
 * https://oeis.org/A134840
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   Array A(r,c) = Sum_{e | gcd(r,c)} c/e; a(n) is read by
 *            antidiagonals, with a(n) = A(d+1-t, t) where n = d(d-1)/2 + t, 1
 *            <= t <= d
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A134840_gcd(idx_t x, idx_t y)
{
    while (y != 0) {
        idx_t t = x % y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    /* smallest d with d(d+1)/2 >= n */
    idx_t lo = 1, hi = n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        unsigned __int128 tri = (unsigned __int128)mid * (mid + 1) / 2;
        if (tri >= n)
            hi = mid;
        else
            lo = mid + 1;
    }
    idx_t d = lo;
    idx_t before = (idx_t)((unsigned __int128)(d - 1) * d / 2);
    idx_t c = n - before;      /* 1..d */
    idx_t r = d + 1 - c;
    idx_t g = A134840_gcd(r, c);

    /* sum over divisors e of g of c/e */
    seq_t sum = 0;
    for (idx_t e = 1; e * e <= g; e++) {
        if (g % e == 0) {
            sum += (seq_t)(c / e);
            idx_t f = g / e;
            if (f != e)
                sum += (seq_t)(c / f);
        }
    }
    return sum;
}
