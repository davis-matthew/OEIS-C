/*
 * A323899  Dirichlet inverse of A287896 (A001511(n)*A002487(n)).
 * https://oeis.org/A323899
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1; a(n) = -Sum_{d|n, d>1} A287896(d)*a(n/d), where
 *            A287896(n) = A001511(n)*A002487(n) (Dirichlet inverse)
 * Range:     i8 n <= 329, i16 n <= 16384, i32 n <= 16384, i64 n <= 16384,
 *            i128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A323899_b = NULL;
static idx_t A323899_n = 0;

static void A323899_build(idx_t N)
{
    idx_t cap = 64;
    while (cap < N) cap <<= 1;
    N = cap;

    seq_t *fu = mem_new(seq_t, (size_t)N + 2);
    seq_t *f = mem_new(seq_t, (size_t)N + 2);
    seq_t *acc = mem_new(seq_t, (size_t)N + 2);
    seq_t *b = mem_new(seq_t, (size_t)N + 2);

    fu[0] = 0;
    fu[1] = 1;
    for (idx_t i = 2; i <= N + 1; i++) {
        if ((i & 1) == 0) fu[i] = fu[i >> 1];
        else fu[i] = fu[i >> 1] + fu[(i >> 1) + 1];
    }
    for (idx_t i = 1; i <= N; i++) {
        idx_t t = i;
        seq_t r = 1;
        while ((t & 1) == 0) { r++; t >>= 1; }
        f[i] = r * fu[i];
    }
    for (idx_t m = 1; m <= N; m++) {
        if (m == 1) b[m] = 1;
        else b[m] = -acc[m];
        if (b[m] == 0) continue;
        for (idx_t k = 2; m * k <= N; k++)
            acc[m * k] += f[k] * b[m];
    }

    mem_free(fu);
    mem_free(f);
    mem_free(acc);
    if (A323899_b) mem_free(A323899_b);
    A323899_b = b;
    A323899_n = N;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    if (n > A323899_n) A323899_build(n);
    return A323899_b[n];
}
