/*
 * A194897  Rectangular array, by antidiagonals: row n gives the positions of
 *          n in the fractal sequence A194896; an interspersion.
 * https://oeis.org/A194897
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   antidiagonal d, i-th entry (1<=i<=d) is the position of i in
 *            A194896 row d: a(n) = d(d-1)/2 + 1 + #{j in 1..d :
 *            frac(j*sqrt(8)) > frac(i*sqrt(8))}, where d(d-1)/2 < n <=
 *            d(d+1)/2 and i = n - d(d-1)/2. Exact integer comparisons
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static long long A194897_isqrt(long long x)
{
    long long r = 0;
    long long lo = 0, hi = 3037000499LL;
    while (lo <= hi) {
        long long m = lo + (hi - lo) / 2;
        if (m * m <= x) { r = m; lo = m + 1; } else hi = m - 1;
    }
    return r;
}

/* true if frac(j*sqrt8) > frac(i*sqrt8) */
static int A194897_greater(long long j, long long i)
{
    long long d = j - i;
    if (d == 0) return 0;
    long long m = A194897_isqrt(8 * j * j) - A194897_isqrt(8 * i * i);
    long long d2 = 8 * d * d, m2 = m * m;
    if (d > 0) return (m < 0) || (d2 > m2);
    return (m < 0) && (m2 > d2);
}

seq_t a(idx_t n)
{
    unsigned long long N = (unsigned long long)n;
    unsigned long long d = 1;
    while (d * (d + 1) / 2 < N) d++;
    unsigned long long i = N - d * (d - 1) / 2;
    long long cnt = 0;
    for (long long j = 1; j <= (long long)d; j++)
        if (A194897_greater(j, (long long)i)) cnt++;
    return (seq_t)d * ((seq_t)d - 1) / 2 + 1 + (seq_t)cnt;
}
