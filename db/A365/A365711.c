/*
 * A365711  Dirichlet inverse of balanced ternary enumeration of integers
 *          (A117966).
 * https://oeis.org/A365711
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(1) = 1, a(n) = -Sum_{d|n, d<n} A117966(n/d)*a(d);
 *            A117966(0)=0, A117966(3n)=3*A117966(n),
 *            A117966(3n+1)=3*A117966(n)+1, A117966(3n+2)=3*A117966(n)-1
 * Range:     i8 n <= 81, i16 n <= 3219, i32 n <= 19683, i64 n <= 19683,
 *            i128 n <= 19683, big any n
 * Validated: full, pass, 19683 terms through n = 19683 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A365711_tab = NULL;
static idx_t A365711_cap = 0;

static void A365711_build(idx_t N)
{
    size_t sz = (size_t)N + 1;
    seq_t *f = mem_new(seq_t, sz);
    seq_t *acc = mem_new(seq_t, sz);
    seq_t *res = mem_new(seq_t, sz);
    idx_t k, m, j;
    for (k = 1; k <= N; k++) {
        int r = (int)(k % 3);
        seq_t b = f[(size_t)(k / 3)] * (seq_t)3;
        if (r == 1) b = b + (seq_t)1;
        else if (r == 2) b = b - (seq_t)1;
        f[(size_t)k] = b;
    }
    for (m = 1; m <= N; m++) {
        seq_t am;
        if (m == 1) am = (seq_t)1;
        else am = (seq_t)0 - acc[(size_t)m];
        res[(size_t)m] = am;
        for (k = 2, j = 2 * m; j <= N; k++, j += m) {
            acc[(size_t)j] += f[(size_t)k] * am;
        }
    }
    mem_free(f);
    mem_free(acc);
    if (A365711_tab) mem_free(A365711_tab);
    A365711_tab = res;
    A365711_cap = N;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (n > A365711_cap) {
        idx_t N = A365711_cap * 2;
        if (N < n) N = n;
        if (N < 1024) N = 1024;
        A365711_build(N);
    }
    return A365711_tab[(size_t)n];
}
