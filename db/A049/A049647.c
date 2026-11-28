/*
 * A049647  a(n) = T(n,n+2), array T given by A049639.
 * https://oeis.org/A049647
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + [m>=1] + Sum_{d>=1} mu(d)*floor(m/d)*floor((m+1)/d),
 *            where m = floor(n/2) (counts coprime pairs 1<=x<=m, 1<=y<=m+1,
 *            plus axis lines)
 * Range:     u8 n <= 39, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 58 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)(n / 2);
    if (m == 0) return (seq_t)1;
    size_t L = (size_t)m + 1;
    signed char *mu = (signed char *)malloc(L + 1);
    unsigned char *comp = (unsigned char *)calloc(L + 1, 1);
    uint32_t *pr = (uint32_t *)malloc(sizeof(uint32_t) * (L + 1));
    size_t pc = 0;
    mu[1] = 1;
    for (size_t i = 2; i <= L; i++) {
        if (!comp[i]) { pr[pc++] = (uint32_t)i; mu[i] = -1; }
        for (size_t k = 0; k < pc; k++) {
            size_t v = i * pr[k];
            if (v > L) break;
            comp[v] = 1;
            if (i % pr[k] == 0) { mu[v] = 0; break; }
            mu[v] = (signed char)(-mu[i]);
        }
    }
    long long s = 0;
    for (uint64_t d = 1; d <= m; d++) {
        if (mu[d] == 0) continue;
        s += (long long)mu[d] * (long long)((m / d) * ((m + 1) / d));
    }
    free(mu); free(comp); free(pr);
    return (seq_t)s + (seq_t)2;
}
