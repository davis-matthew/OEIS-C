/*
 * A157308  G.f. A(x) satisfies the condition that both A(x) and F(x) =
 *          A(x*F(x)) = g.f. of A155585 have zeros for every other coefficient
 *          after initial terms; g.f. of dual sequence A157309 satisfies the
 *          same condition.
 * https://oeis.org/A157308
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   F(x) = sum A155585(n) x^n (e.g.f. exp(x)/cosh(x)) and A(x*F(x))
 *            = F(x), i.e. A(x) = x/serreverse(x*F(x)). Coefficients are
 *            solved from a(n) = f(n) - Sum_{k<n} a(k)*[x^(n-k)] F(x)^k, with
 *            a(0) = 1
 * Range:     i8 n <= 7, i16 n <= 9, i32 n <= 15, i64 n <= 23, i128 n <= 27,
 *            big any n
 * Validated: partial, pass, 28 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A157308_cache = NULL;
static idx_t A157308_cn = 0;

static void A157308_build(idx_t N)
{
    size_t W = (size_t)N + 1;
    seq_t *f = mem_new(seq_t, W);
    seq_t *old = mem_new(seq_t, W + 1);
    seq_t *cur = mem_new(seq_t, W + 1);
    seq_t *P = mem_new(seq_t, W * W);
    seq_t *a = mem_new(seq_t, W);
    size_t n, k, j, i;

    /* Euler zigzag numbers via Entringer triangle (additions only) */
    old[0] = 1;
    f[0] = 1;
    for (n = 1; n < W; n++) {
        cur[0] = 0;
        for (k = 1; k <= n; k++) cur[k] = cur[k - 1] + old[n - k];
        if (n & 1) {
            seq_t v = cur[n];
            if (((n - 1) >> 1) & 1) v = -v;
            f[n] = v;
        } else {
            f[n] = 0;
        }
        for (k = 0; k <= n; k++) old[k] = cur[k];
    }

    /* P[k][j] = [x^j] F^k */
    for (j = 0; j < W; j++) P[j] = (j == 0) ? 1 : 0;
    for (k = 1; k < W; k++) {
        for (j = 0; j + k < W; j++) {
            seq_t s = 0;
            for (i = 0; i <= j; i++) s += P[(k - 1) * W + i] * f[j - i];
            P[k * W + j] = s;
        }
    }

    for (n = 0; n < W; n++) {
        seq_t s = f[n];
        for (k = 0; k < n; k++) s -= a[k] * P[k * W + (n - k)];
        a[n] = s;
    }

    if (A157308_cache) mem_free(A157308_cache);
    A157308_cache = a;
    A157308_cn = N + 1;
    mem_free(f);
    mem_free(old);
    mem_free(cur);
    mem_free(P);
}

seq_t a(idx_t n)
{
    if (n >= A157308_cn) {
        idx_t N = n < 40 ? 40 : n;
        A157308_build(N);
    }
    return A157308_cache[n];
}
