/*
 * A049749  a(n) = Sum_{i=0..2n} (-1)^i * T(i,2n-i), array T as in A049747.
 * https://oeis.org/A049749
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..2n} (-1)^i * T(i,2n-i), where T(i,j) = 2 +
 *            #{(x,y): x,y>=1, gcd(x,y)=1, x^2+y^2 <= i^2+j^2} for (i,j) !=
 *            (0,0), and T(0,0) = 0 (direct count)
 * Range:     u8 n <= 11, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static unsigned long long A049749_gcd(unsigned long long a, unsigned long long b)
{
    while (b) { unsigned long long t = a % b; a = b; b = t; }
    return a;
}

static unsigned long long A049749_T(unsigned long long i, unsigned long long j)
{
    unsigned long long r2 = i * i + j * j;
    if (r2 == 0) return 0;
    unsigned long long cnt = 2;
    unsigned long long x = 1;
    unsigned long long y = 0;
    while ((y + 1) * (y + 1) <= r2) ++y;   /* y = floor sqrt(r2) */
    for (x = 1; x * x < r2; ++x) {
        while (y > 0 && x * x + y * y > r2) --y;
        for (unsigned long long yy = 1; yy <= y; ++yy)
            if (A049749_gcd(x, yy) == 1) ++cnt;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    unsigned long long m = (unsigned long long)n * 2ULL;
    seq_t pos = 0, neg = 0;
    for (unsigned long long i = 0; i <= m; ++i) {
        seq_t t = (seq_t)A049749_T(i, m - i);
        if (i & 1) neg += t; else pos += t;
    }
    return pos - neg;
}
