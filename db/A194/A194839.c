/*
 * A194839  Rectangular array, by antidiagonals: row n gives the positions of
 *          n in the fractal sequence A194838; an interspersion.
 * https://oeis.org/A194839
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = r(r-1)/2 + (rank of n in row r of A194838), with r =
 *            n+k-1; the rank of i in row r is 1 + #{k <= r : frac(k*sqrt(3))
 *            < frac(i*sqrt(3))}, compared exactly in integers. Antidiagonal d
 *            is read as T(1,d), T(2,d-1), ..., T(d,1)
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

static long long A194839_fl3(long long k)
{
    /* floor(k*sqrt(3)) = isqrt(3*k*k) */
    unsigned long long v = 3ULL * (unsigned long long)k * (unsigned long long)k;
    unsigned long long s = (unsigned long long)sqrtl((long double)v);
    while (s > 0 && s * s > v) --s;
    while ((s + 1) * (s + 1) <= v) ++s;
    return (long long)s;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    /* diagonal d: smallest d with d(d+1)/2 >= n */
    unsigned long long d = (unsigned long long)((sqrtl(8.0L * (long double)n + 1.0L) - 1.0L) / 2.0L);
    if (d < 1) d = 1;
    while ((unsigned __int128)d * (d + 1) / 2 < (unsigned __int128)n) ++d;
    while (d > 1 && (unsigned __int128)(d - 1) * d / 2 >= (unsigned __int128)n) --d;
    unsigned long long prev = (unsigned long long)((unsigned __int128)d * (d - 1) / 2);
    unsigned long long p = (unsigned long long)n - prev;   /* 1..d */
    long long i = (long long)p;
    long long r = (long long)d;
    long long fi = A194839_fl3(i);
    long long rank = 1;
    long long k;
    for (k = 1; k <= r; ++k) {
        if (k == i) continue;
        long long fk = A194839_fl3(k);
        long long m = i - k;
        long long D = fi - fk;
        bool gt;   /* m*sqrt3 - D > 0  <=> frac_k < frac_i */
        long long m2 = 3 * m * m;
        long long D2 = D * D;
        if (m > 0) {
            gt = (D <= 0) ? true : (m2 > D2);
        } else {
            gt = (D >= 0) ? false : (m2 < D2);
        }
        if (gt) ++rank;
    }
    return (seq_t)prev + (seq_t)rank;
}
