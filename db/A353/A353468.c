/*
 * A353468  Dirichlet inverse of A353467.
 * https://oeis.org/A353468
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A353467(A252463(n)); A353467(1) = 1, A353467(n) =
 *            -Sum_{d|n, d<n} A353467(A252463(n/d)) * A353467(d);
 *            A252463(1)=1, A252463(2n)=n, A252463(2n+1)=prod prevprime(p)^e.
 *            Computed with a memoized table
 * Range:     i8 n <= 127, i16 n <= 2303, i32 n <= 16384, i64 n <= 16384,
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

static seq_t *a353468_tab = NULL;
static idx_t a353468_N = 0;

static void a353468_build(idx_t N)
{
    idx_t i, k;
    idx_t *spf = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    idx_t *pp = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    idx_t *f = (idx_t *)malloc((size_t)(N + 1) * sizeof(idx_t));
    seq_t *t;
    idx_t last;
    if (!spf || !pp || !f) { free(spf); free(pp); free(f); return; }
    for (i = 0; i <= N; i++) { spf[i] = 0; pp[i] = 0; }
    for (i = 2; i <= N; i++) {
        if (spf[i] == 0) {
            idx_t j;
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
            if (e != k && k > 1)
                s += t[f[k]] * t[e];
        }
        t[i] = -s;
    }
    free(spf); free(pp); free(f);
    if (a353468_tab) mem_free(a353468_tab);
    a353468_tab = t;
    a353468_N = N;
}

static idx_t a353468_prevprime(idx_t n)
{
    idx_t p = n - 1;
    for (;; --p) {
        idx_t d;
        bool ok = (p >= 2);
        for (d = 2; ok && d * d <= p; d++)
            if (p % d == 0) ok = false;
        if (ok) return p;
    }
}

static idx_t a353468_shift(idx_t n)
{
    idx_t m, p, res;
    if (n == 1) return 1;
    if ((n & 1u) == 0u) return n >> 1;
    m = n;
    res = 1;
    for (p = 3; p <= m / p; p += 2) {
        if (m % p == 0) {
            idx_t q = a353468_prevprime(p);
            while (m % p == 0) { m /= p; res *= q; }
        }
    }
    if (m > 1) res *= a353468_prevprime(m);
    return res;
}

seq_t a(idx_t n)
{
    idx_t m;
    if (n < 1) return (seq_t)0;
    m = a353468_shift(n);
    if (m > a353468_N) {
        idx_t N = a353468_N * 2;
        if (N < m) N = m;
        if (N < 64) N = 64;
        a353468_build(N);
    }
    return a353468_tab[m];
}
