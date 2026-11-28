/*
 * A049756  a(n) = T(n,1), array T as in A049747.
 * https://oeis.org/A049756
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2 + Sum_{d>=1} mu(d)*N(floor((n^2+1)/d^2)), where N(m) =
 *            #{x,y>=1 : x^2+y^2 <= m}; this counts the primitive lattice
 *            directions in the disk of radius sqrt(n^2+1), including the two
 *            axis directions. Computed by a Moebius sum with a two-pointer
 *            count
 * Range:     u8 n <= 15, u16 n <= 53, u32 n <= 53, u64 n <= 53, u128 n <= 53,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 53 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    size_t nn = (size_t)n;
    size_t lim = nn + 2;
    int *mu = (int *)malloc(lim * sizeof(int));
    int *comp = (int *)malloc(lim * sizeof(int));
    size_t *pr = (size_t *)malloc(lim * sizeof(size_t));
    size_t pc = 0;
    if (!mu || !comp || !pr) exit(EXIT_FAILURE);
    for (size_t i = 0; i < lim; ++i) comp[i] = 0;
    mu[0] = 0;
    if (lim > 1) mu[1] = 1;
    for (size_t i = 2; i < lim; ++i) {
        if (!comp[i]) { pr[pc++] = i; mu[i] = -1; }
        for (size_t k = 0; k < pc && i * pr[k] < lim; ++k) {
            size_t v = i * pr[k];
            comp[v] = 1;
            if (i % pr[k] == 0) { mu[v] = 0; break; }
            mu[v] = -mu[i];
        }
    }

    seq_t R2 = (seq_t)n * (seq_t)n + 1;
    seq_t pos = 0, neg = 0;
    size_t dmax = nn < 1 ? 1 : nn;
    for (size_t d = 1; d <= dmax; ++d) {
        if (mu[d] == 0) continue;
        seq_t m = R2 / ((seq_t)d * (seq_t)d);
        if (m == 0) continue;
        seq_t y = (seq_t)(n / d) + 2;
        while (y > 0 && y * y > m) --y;
        seq_t cnt = 0;
        for (seq_t x = 1; y > 0; ++x) {
            while (y > 0 && x * x + y * y > m) --y;
            if (y == 0) break;
            cnt += y;
        }
        if (mu[d] > 0) pos += cnt; else neg += cnt;
    }
    free(mu); free(comp); free(pr);
    return (seq_t)2 + pos - neg;
}
