/*
 * A377585  E.g.f.: exp(Sum_{k>=1} A057660(k) * x^k).
 * https://oeis.org/A377585
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   E.g.f. exp(Sum_{k>=1} c(k) x^k) with c(k)=A057660(k)=Sum_{d|k}
 *            d*phi(d); a(0)=1, a(n) = Sum_{k=1..n} k*(n-1)!/(n-k)! * c(k) *
 *            a(n-k)
 * Range:     u8 n <= 3, u16 n <= 5, u32 n <= 9, u64 n <= 16, u128 n <= 28,
 *            big any n
 * Validated: full, pass, 401 terms through n = 400 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    idx_t *phi = mem_new(idx_t, N + 1);
    seq_t *c = mem_new(seq_t, N + 1);
    seq_t *f = mem_new(seq_t, N + 1);
    size_t i, j, k;
    for (i = 0; i <= N; i++) phi[i] = (idx_t)i;
    for (i = 2; i <= N; i++) {
        if (phi[i] == (idx_t)i) {
            for (j = i; j <= N; j += i) phi[j] -= phi[j] / (idx_t)i;
        }
    }
    for (i = 1; i <= N; i++) {
        seq_t t = (seq_t)i * (seq_t)phi[i];
        for (j = i; j <= N; j += i) c[j] += t;
    }
    f[0] = 1;
    for (size_t m = 1; m <= N; m++) {
        seq_t sum = 0;
        seq_t ff = 1; /* (m-1)(m-2)...(m-k+1) */
        for (k = 1; k <= m; k++) {
            sum += (seq_t)k * ff * c[k] * f[m - k];
            ff = ff * (seq_t)(m - k);
        }
        f[m] = sum;
    }
    seq_t res = f[N];
    mem_free(phi);
    mem_free(c);
    mem_free(f);
    return res;
}
