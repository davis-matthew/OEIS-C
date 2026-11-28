/*
 * A144736  Triangle read by rows, A051731 * A000012 * A051731 * A054533.
 * https://oeis.org/A144736
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabl, sign
 * Formula:   T(n,k) = Sum_{m=k..n} (Sum_{i=m,2m,..<=n} #{a|n : a>=i}) *
 *            c_m(k), i.e. triangle = A051731 * A000012 * A051731 * A054533
 *            (lower-triangular matrices), c_m(k) = Sum_{d|gcd(m,k)}
 *            d*mu(m/d); a(n) read row-wise
 * Range:     i8 n <= 66, i16 n <= 66, i32 n <= 66, i64 n <= 66, i128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long tri_mob(unsigned long long m)
{
    long long r = 1;
    unsigned long long p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            r = -r;
        }
    }
    if (m > 1) r = -r;
    return r;
}

static unsigned long long tri_gcd(unsigned long long a, unsigned long long b)
{
    while (b) { unsigned long long t = a % b; a = b; b = t; }
    return a;
}

static long long tri_ramanujan(unsigned long long m, unsigned long long k)
{
    unsigned long long g = tri_gcd(m, k), d;
    long long s = 0;
    for (d = 1; d <= g; d++)
        if (g % d == 0)
            s += (long long)d * tri_mob(m / d);
    return s;
}

seq_t a(idx_t n)
{
    unsigned long long lo = 1, hi = 1, r, k, m, i, x;
    unsigned long long N = (unsigned long long)n;
    long long total = 0;

    while ((unsigned __int128)hi * (hi + 1) / 2 < N) hi <<= 1;
    while (lo < hi) {
        unsigned long long mid = lo + (hi - lo) / 2;
        if ((unsigned __int128)mid * (mid + 1) / 2 >= N) hi = mid;
        else lo = mid + 1;
    }
    r = lo;
    k = N - r * (r - 1) / 2;

    for (m = k; m <= r; m++) {
        long long c = tri_ramanujan(m, k);
        long long dld = 0;
        if (c == 0) continue;
        for (i = m; i <= r; i += m) {
            for (x = i; x <= r; x++)
                if (r % x == 0) dld++;
        }
        total += dld * c;
    }
    return (seq_t)total;
}
