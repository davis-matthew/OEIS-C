/*
 * A194845  Rectangular array, by antidiagonals: row n gives the positions of
 *          n in the fractal sequence A194844; an interspersion.
 * https://oeis.org/A194845
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   A194845(n) = r(r-1)/2 + 1 + #{k in 1..r : frac(k*sqrt(5)) <
 *            frac(i*sqrt(5))}, where n lies on antidiagonal r (r(r-1)/2 < n
 *            <= r(r+1)/2), i = n - r(r-1)/2 is the row, and the column is j =
 *            r+1-i. This is the position of i in row r of A194844, computed
 *            by exact integer comparison of fractional parts
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <math.h>

static unsigned long long A194845_fl5(unsigned long long k)
{
    unsigned long long v = 5ULL * k * k;
    unsigned long long s = (unsigned long long)sqrt((double)v);
    while (s * s > v) --s;
    while ((s + 1) * (s + 1) <= v) ++s;
    return s;
}

seq_t a(idx_t n)
{
    unsigned long long N = (unsigned long long)n;
    if (N == 0) return 0;
    unsigned long long r = 1;
    unsigned long long cum = 1;
    while (cum < N) { ++r; cum += r; }
    unsigned long long before = cum - r;
    unsigned long long i = N - before;
    long long fi = (long long)A194845_fl5(i);
    long long cnt = 0;
    for (unsigned long long k = 1; k <= r; ++k) {
        if (k == i) continue;
        long long d = (long long)k - (long long)i;
        long long e = (long long)A194845_fl5(k) - fi;
        /* frac(k s) < frac(i s)  <=>  d*sqrt5 < e */
        int less;
        if (d > 0) {
            less = (e > 0) && (5LL * d * d < e * e);
        } else {
            if (e > 0) less = 1;
            else less = (5LL * d * d > e * e);
        }
        if (less) ++cnt;
    }
    unsigned long long res = r * (r - 1) / 2 + 1 + (unsigned long long)cnt;
    return (seq_t)res;
}
