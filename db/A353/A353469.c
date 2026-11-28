/*
 * A353469  Sum of A353467 and its Dirichlet inverse.
 * https://oeis.org/A353469
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A353467(n) + A353467(A252463(n)); A353467(1)=1,
 *            A353467(n) = -Sum_{d|n, d<n} A353467(A252463(n/d))*A353467(d);
 *            A252463(1)=1, A252463(2n)=n, A252463(2n+1)=A064989(2n+1)
 * Range:     i8 n <= 95, i16 n <= 1535, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *s353469_tab = NULL;
static idx_t s353469_N = 0;

static void s353469_build(idx_t N)
{
    idx_t i, j, k;
    idx_t *spf = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    idx_t *pp = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    idx_t *f = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    seq_t *t;
    idx_t last;
    if (!spf || !pp || !f) { free(spf); free(pp); free(f); return; }
    for (i = 0; i <= N; i++) { spf[i] = 0; pp[i] = 0; }
    for (i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= N; j += i)
                if (spf[j] == 0) spf[j] = i;
        }
    }
    last = 1;
    for (i = 2; i <= N; i++)
        if (spf[i] == i) { pp[i] = last; last = i; }
    f[0] = 0;
    if (N >= 1) f[1] = 1;
    for (i = 2; i <= N; i++) {
        if ((i & 1u) == 0u) f[i] = i >> 1;
        else {
            idx_t p = spf[i];
            f[i] = f[i / p] * pp[p];
        }
    }
    t = mem_new(seq_t, (size_t)(N + 1));
    t[0] = (seq_t)0;
    if (N >= 1) t[1] = (seq_t)1;
    for (i = 2; i <= N; i++) {
        seq_t s = (seq_t)0;
        for (k = 1; k * k <= i; k++) {
            if (i % k != 0) continue;
            idx_t e = i / k;
            s += t[f[e]] * t[k];
            if (e != k && k > 1) {
                s += t[f[k]] * t[e];
            }
        }
        t[i] = -s;
    }
    free(spf); free(pp); free(f);
    if (s353469_tab) mem_free(s353469_tab);
    s353469_tab = t;
    s353469_N = N;
}

static seq_t s353469_A353467(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (n > s353469_N) {
        idx_t N = s353469_N * 2;
        if (N < n) N = n;
        if (N < 64) N = 64;
        s353469_build(N);
    }
    return s353469_tab[n];
}

static idx_t s353469_prev_prime(idx_t p)
{
    idx_t q = p - 1;
    for (;; --q) {
        bool ok = (q >= 2);
        idx_t d;
        for (d = 2; ok && d * d <= q; d++)
            if (q % d == 0) ok = false;
        if (ok) return q;
    }
}

static idx_t s353469_A252463(idx_t n)
{
    idx_t m, p, result;
    if (n <= 1) return 1;
    if ((n & 1u) == 0u) return n >> 1;
    m = n;
    result = 1;
    for (p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            idx_t q = s353469_prev_prime(p);
            while (m % p == 0) { m /= p; result *= q; }
        }
    }
    if (m > 1) result *= s353469_prev_prime(m);
    return result;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    return s353469_A353467(n) + s353469_A353467(s353469_A252463(n));
}
