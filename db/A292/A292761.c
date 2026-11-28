/*
 * A292761  Expansion of e.g.f. (tan x + sec x)^2*(E.g.f. for A000738).
 * https://oeis.org/A292761
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   e.g.f. (tan x + sec x)^2 * B(x), B = e.g.f. of A000738; a(n) =
 *            Sum_{k=0..n} C(n,k) * S(n-k) * A000738(k), S(m) = Sum_j C(m,j)
 *            E(j) E(m-j), E = Euler zigzag numbers (E(0)=E(1)=1, 2E(m+1)=S(m)
 *            for m>=1)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 21, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

#define A738_MAX 10010

static seq_t a738_row[2][A738_MAX];
static seq_t a738_vals[A738_MAX];
static seq_t a738_fa, a738_fb;
static idx_t a738_done = 0;
static int a738_cur = 0;

static seq_t A000738_a(idx_t n) {
    if (n >= A738_MAX) return 0;
    if (a738_done == 0) {
        a738_row[0][0] = 0;
        a738_vals[0] = 0;
        a738_fa = 0;
        a738_fb = 1;
        a738_cur = 0;
        a738_done = 1;
    }
    while (a738_done <= n) {
        idx_t i = a738_done;
        seq_t *p = a738_row[a738_cur];
        seq_t *c = a738_row[a738_cur ^ 1];
        c[0] = a738_fb;
        for (idx_t k = 1; k <= i; k++) {
            c[k] = c[k - 1] + p[i - k];
        }
        a738_vals[i] = c[i];
        seq_t t = a738_fa + a738_fb;
        a738_fa = a738_fb;
        a738_fb = t;
        a738_cur ^= 1;
        a738_done++;
    }
    return a738_vals[n];
}

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    size_t W = N + 1;
    seq_t *C = mem_new(seq_t, W * W);
    seq_t *E = mem_new(seq_t, W + 1);
    seq_t *S = mem_new(seq_t, W);
    for (size_t i = 0; i <= N; i++) {
        C[i * W] = 1;
        for (size_t j = 1; j <= i; j++) {
            seq_t v = C[(i - 1) * W + j - 1];
            if (j <= i - 1) v += C[(i - 1) * W + j];
            C[i * W + j] = v;
        }
    }
    E[0] = 1;
    E[1] = 1;
    for (size_t m = 0; m <= N; m++) {
        seq_t s = 0;
        for (size_t j = 0; j <= m; j++) s += C[m * W + j] * E[j] * E[m - j];
        S[m] = s;
        if (m >= 1) E[m + 1] = s / 2;
    }
    seq_t r = 0;
    for (size_t k = 1; k <= N; k++) {
        r += C[N * W + k] * S[N - k] * A000738_a((idx_t)k);
    }
    mem_free(C);
    mem_free(E);
    mem_free(S);
    return r;
}
