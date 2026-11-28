/*
 * A114699  A000799(n) - A064355(n).
 * https://oeis.org/A114699
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = floor(2^(n+1)/(n+1)) - A064355(n+1) = floor(T/N) with
 *            N=n+1, T = -Sum_{d|N, d odd, d>1} mu(d)*2^(N/d)
 * Range:     u8 n <= 22, u16 n <= 46, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 76 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A114699_p2(idx_t e)
{
    seq_t r = 1;
    while (e--) r <<= 1;
    return r;
}

static int A114699_mu(idx_t n)
{
    int mu = 1;
    for (idx_t p = 2; p * p <= n; ++p) {
        if (n % p == 0) {
            n /= p;
            if (n % p == 0) return 0;
            mu = -mu;
        }
    }
    if (n > 1) mu = -mu;
    return mu;
}

seq_t a(idx_t n)
{
    idx_t N = n + 1;
    seq_t pos = 0, neg = 0;
    for (idx_t d = 3; d <= N; d += 2) {
        if (N % d != 0) continue;
        int mu = A114699_mu(d);
        if (mu == 0) continue;
        seq_t t = A114699_p2(N / d);
        if (mu > 0) neg += t;   /* T = -sum mu*2^(N/d) */
        else pos += t;
    }
    seq_t T = pos - neg;
    return T / (seq_t)N;
}
