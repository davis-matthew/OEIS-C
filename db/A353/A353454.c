/*
 * A353454  a(1) = 1, for n > 1, a(n) = -Sum_{d|n, d<n} a(A064989(n)) * a(d).
 * https://oeis.org/A353454
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1; for n > 1, a(n) = -Sum_{d|n, d<n} a(A064989(n)) *
 *            a(d), computed by a sieve over divisors
 * Range:     i8 n <= 363, i16 n <= 1481, i32 n <= 5509, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *a353454_A = NULL;
static size_t a353454_cap = 0;

static void a353454_build(size_t N)
{
    size_t m, k;
    uint64_t *spf = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    uint64_t *prv = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    uint64_t *g = (uint64_t *)calloc(N + 1, sizeof(uint64_t));
    seq_t *A = mem_new(seq_t, N + 1);
    seq_t *S = mem_new(seq_t, N + 1);
    uint64_t last = 1;

    for (m = 2; m <= N; m++) {
        if (spf[m] == 0) {
            for (k = m; k <= N; k += m)
                if (spf[k] == 0) spf[k] = m;
            prv[m] = last;
            last = m;
        }
    }
    g[1] = 1;
    for (m = 2; m <= N; m++) {
        uint64_t p = spf[m];
        g[m] = g[m / p] * (p == 2 ? 1 : prv[p]);
    }
    A[1] = 1;
    for (m = 1; m <= N; m++) {
        if (m > 1) A[m] = -(A[g[m]] * S[m]);
        for (k = 2 * m; k <= N; k += m) S[k] += A[m];
    }
    free(spf);
    free(prv);
    free(g);
    mem_free(S);
    if (a353454_A) mem_free(a353454_A);
    a353454_A = A;
    a353454_cap = N;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if ((size_t)n > a353454_cap) {
        size_t N = a353454_cap * 2;
        if (N < 1024) N = 1024;
        if (N < (size_t)n) N = (size_t)n;
        a353454_build(N);
    }
    return a353454_A[(size_t)n];
}
