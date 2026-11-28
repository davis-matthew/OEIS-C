/*
 * A347086  Difference between the Dirichlet inverse of -A168036, n -
 *          A003415(n) and the Dirichlet inverse of A129283, n + A003415(n),
 *          where A003415 is the Arithmetic derivative of n.
 * https://oeis.org/A347086
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A347082(n) - A347084(n), where A347082 and A347084 are
 *            the Dirichlet inverses of n - A003415(n) and n + A003415(n);
 *            each inverse comes from g(1) = 1, g(n) = -Sum_{d|n, d>1}
 *            f(d)*g(n/d), computed with a sieve
 * Range:     i8 n <= 65, i16 n <= 4095, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A347086_tab = 0;
static idx_t A347086_cap = 0;

/* Dirichlet inverse of f (f[1] = 1) up to N, returned as a new table */
static seq_t *A347086_inverse(const seq_t *f, idx_t N)
{
    idx_t d, m;
    seq_t *g = mem_new(seq_t, N + 1);
    g[1] = 1;
    for (d = 1; d <= N; d++) {
        if (d > 1) g[d] = -g[d];   /* g[d] currently holds the accumulated sum */
        seq_t gd = g[d];
        for (m = 2; d * m <= N; m++)
            g[d * m] += gd * f[m];
    }
    return g;
}

static void A347086_build(idx_t N)
{
    idx_t i, m;
    seq_t *der, *f1, *f2, *g1, *g2;
    idx_t *spf;

    if (A347086_tab) {
        mem_free(A347086_tab);
        A347086_tab = 0;
    }
    der = mem_new(seq_t, N + 1);
    f1 = mem_new(seq_t, N + 1);
    f2 = mem_new(seq_t, N + 1);
    spf = mem_new(idx_t, N + 1);

    for (i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            for (m = i; m <= N; m += i)
                if (spf[m] == 0) spf[m] = i;
        }
    }
    der[0] = 0;
    if (N >= 1) der[1] = 0;
    for (i = 2; i <= N; i++) {
        idx_t p = spf[i];
        idx_t q = i / p;
        der[i] = (seq_t)q + (seq_t)p * der[q];
    }
    for (i = 1; i <= N; i++) {
        f1[i] = (seq_t)i - der[i];
        f2[i] = (seq_t)i + der[i];
    }
    g1 = A347086_inverse(f1, N);
    g2 = A347086_inverse(f2, N);
    for (i = 1; i <= N; i++)
        g1[i] = g1[i] - g2[i];

    mem_free(der);
    mem_free(f1);
    mem_free(f2);
    mem_free(g2);
    mem_free(spf);
    A347086_tab = g1;
    A347086_cap = N;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n > A347086_cap || !A347086_tab) {
        idx_t N = n < 2048 ? 2048 : n;
        A347086_build(N);
    }
    return A347086_tab[n];
}
