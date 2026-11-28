/*
 * A049748  a(n) = Sum_{i=0..n} T(i,n-i), array T as in A049747.
 * https://oeis.org/A049748
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), where T(i,j) = 2 + #{(x,y):
 *            x,y>=1, gcd(x,y)=1, x^2+y^2 <= i^2+j^2} for (i,j) != (0,0), and
 *            T(0,0) = 0 (direct count)
 * Range:     u8 n <= 8, u16 n <= 34, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>

static unsigned long long A049748_gcd(unsigned long long a, unsigned long long b)
{
    while (b) {
        unsigned long long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

static unsigned long long A049748_T(unsigned long long i, unsigned long long j)
{
    unsigned long long r2 = i * i + j * j;
    if (r2 == 0) return 0;
    unsigned long long R = 0;
    while ((R + 1) * (R + 1) <= r2) ++R;
    unsigned long long cnt = 2;
    unsigned long long x = R;
    for (unsigned long long y = 1; y <= R; ++y) {
        while (x > 0 && x * x + y * y > r2) --x;
        if (x == 0) break;
        for (unsigned long long k = 1; k <= x; ++k)
            if (A049748_gcd(k, y) == 1) ++cnt;
    }
    return cnt;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    unsigned long long N = (unsigned long long)n;
    for (unsigned long long i = 0; i <= N; ++i)
        total += (seq_t)A049748_T(i, N - i);
    return total;
}
