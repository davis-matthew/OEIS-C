/*
 * A338560  Denominators of the fractions f(n) such that (6/Pi^2)*f(n) is the
 *          asymptotic density of the numbers k with A280292(k) = sopfr(k) -
 *          sopf(k) = n.
 * https://oeis.org/A338560
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, frac
 * Formula:   f(n) = sum over powerful P with sopfr(P)-sopf(P)=n of
 *            prod_{p^e||P} 1/(p^(e-1)*(p+1)); a(n) = denominator of f(n) in
 *            lowest terms (computed by DP over primes)
 * Range:     u8 n <= 4, u16 n <= 10, u32 n <= 14, u64 n <= 24, u128 n <= 41,
 *            big any n
 * Validated: full, pass, 215 terms through n = 214 (2026-11-26)
 * Helpers:   gcd, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/gcd.h"
#include "../utils/mem.h"

static void A338560_add(seq_t *n1, seq_t *d1, seq_t n2, seq_t d2)
{
    if (n2 == 0) return;
    if (*n1 == 0) { *n1 = n2; *d1 = d2; return; }
    seq_t g = gcd(*d1, d2);
    seq_t a = *d1 / g, b = d2 / g;
    seq_t num = (*n1) * b + n2 * a;
    seq_t den = a * d2;
    seq_t h = gcd(num, den);
    if (h > 1) { num /= h; den /= h; }
    *n1 = num; *d1 = den;
}

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *num = mem_new(seq_t, N + 1);
    seq_t *den = mem_new(seq_t, N + 1);
    for (size_t i = 0; i <= N; i++) { num[i] = 0; den[i] = 1; }
    num[0] = 1;

    char *comp = (char *)calloc(N + 2, 1);
    for (size_t p = 2; p <= N; p++) {
        if (comp[p]) continue;
        for (size_t q = p * p; q <= N; q += p) comp[q] = 1;
        /* weights for e = 2.. : step (e-1)*p */
        for (size_t m = N + 1; m-- > 0; ) {
            /* m is target index; add contributions from m - (e-1)p */
            seq_t pe = 1;
            for (size_t k = 1; k * p <= m; k++) {
                pe *= (seq_t)p;                 /* p^k, k = e-1 */
                size_t src = m - k * p;
                if (num[src] == 0) continue;
                seq_t q = pe * (seq_t)(p + 1);
                seq_t nn = num[src];
                seq_t dd = den[src];
                seq_t g = gcd(nn, q);
                nn /= g; q /= g;
                g = gcd(nn, dd);   /* keep reduced */
                (void)g;
                seq_t g2 = gcd(num[src], dd);
                (void)g2;
                dd = dd * q;
                A338560_add(&num[m], &den[m], nn, dd);
            }
        }
    }
    free(comp);
    seq_t res = den[N];
    mem_free(num);
    mem_free(den);
    return res;
}
