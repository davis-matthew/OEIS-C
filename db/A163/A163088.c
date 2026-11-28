/*
 * A163088  (Product{k|n} k$) / n$. Here '$' denotes the swinging factorial
 *          function (A056040).
 * https://oeis.org/A163088
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (Product_{k|n} k$) / n$, where m$ = m!/(floor(m/2)!)^2
 *            (A056040); computed via prime exponents (Legendre), a(0)=1
 * Range:     u8 n <= 11, u16 n <= 17, u32 n <= 29, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static long long A163088_leg(unsigned long long m, unsigned long long p)
{
    long long s = 0;
    while (m) { m /= p; s += (long long)m; }
    return s;
}

static long long A163088_swing_exp(unsigned long long m, unsigned long long p)
{
    return A163088_leg(m, p) - 2 * A163088_leg(m / 2, p);
}

seq_t a(idx_t n)
{
    if (n < 2)
        return (seq_t)1;
    unsigned long long N = (unsigned long long)n;
    long long *e = (long long *)calloc((size_t)N + 1, sizeof(long long));
    char *comp = (char *)calloc((size_t)N + 1, 1);
    for (unsigned long long i = 2; i * i <= N; i++)
        if (!comp[i])
            for (unsigned long long j = i * i; j <= N; j += i)
                comp[j] = 1;
    for (unsigned long long d = 1; d <= N; d++) {
        if (N % d) continue;
        for (unsigned long long p = 2; p <= d; p++) {
            if (comp[p]) continue;
            e[p] += A163088_swing_exp(d, p);
        }
    }
    seq_t res = (seq_t)1;
    for (unsigned long long p = 2; p <= N; p++) {
        if (comp[p]) continue;
        long long ex = e[p] - A163088_swing_exp(N, p);
        for (long long i = 0; i < ex; i++)
            res = res * (seq_t)p;
    }
    free(e);
    free(comp);
    return res;
}
