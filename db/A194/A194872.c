/*
 * A194872  Rectangular array, by antidiagonals: row n gives the positions of
 *          n in the fractal sequence A194871; an interspersion.
 * https://oeis.org/A194872
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   n is on antidiagonal d (smallest d with d(d+1)/2 >= n), at
 *            position i = n - d(d-1)/2. a(n) = d(d-1)/2 + 1 + #{k in 1..d :
 *            frac(k*sqrt(6)) < frac(i*sqrt(6))}. This is the position of i in
 *            row d of A194871. The fractional parts are compared exactly with
 *            integer arithmetic
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <math.h>

typedef unsigned __int128 A194872_u128;

static uint64_t A194872_isqrt128(A194872_u128 x)
{
    uint64_t r = (uint64_t)sqrtl((long double)x);
    while ((A194872_u128)r * r > x) r--;
    while ((A194872_u128)(r + 1) * (r + 1) <= x) r++;
    return r;
}

seq_t a(idx_t n)
{
    /* antidiagonal d: smallest d with d(d+1)/2 >= n */
    uint64_t d = A194872_isqrt128((A194872_u128)8 * n) / 2;
    if (d < 1) d = 1;
    while ((A194872_u128)d * (d + 1) / 2 < n) d++;
    while (d > 1 && (A194872_u128)(d - 1) * d / 2 >= n) d--;

    uint64_t i = (uint64_t)(n - (idx_t)((A194872_u128)d * (d - 1) / 2));
    long long fi = (long long)A194872_isqrt128((A194872_u128)6 * i * i);

    uint64_t cnt = 0;
    for (uint64_t k = 1; k <= d; k++) {
        if (k == i) continue;
        long long fk = (long long)A194872_isqrt128((A194872_u128)6 * k * k);
        long long e = (long long)k - (long long)i;
        long long D = fk - fi;
        bool less;
        /* frac(k r) < frac(i r)  <=>  e*r < D, with r = sqrt(6) */
        if (e > 0) {
            if (D <= 0) less = false;
            else less = (A194872_u128)6 * (A194872_u128)e * (A194872_u128)e
                        < (A194872_u128)D * (A194872_u128)D;
        } else {
            long long ep = -e;
            if (D > 0) less = true;
            else {
                long long nd = -D;
                less = (A194872_u128)6 * (A194872_u128)ep * (A194872_u128)ep
                       > (A194872_u128)nd * (A194872_u128)nd;
            }
        }
        if (less) cnt++;
    }
    return (seq_t)((A194872_u128)d * (d - 1) / 2 + 1 + cnt);
}
