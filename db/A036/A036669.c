/*
 * A036669  Duplicate of A000633.
 * https://oeis.org/A036669
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = A000633(n-1) for n >= 1, a(0) = 0; A000633 = Z(S4,
 *            B(x)-1) with B(x) = 1 + x*Z(S3, B(x)), computed by a multiset DP
 * Range:     i8 n <= 11, i16 n <= 17, i32 n <= 28, i64 n <= 32, i128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A633_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t A633_mchoose(seq_t b, int t) {
    seq_t f[4];
    int i, need2, need3;
    seq_t r = 1;
    for (i = 0; i < t; i++) f[i] = b + i;
    need2 = (t >= 4) ? 3 : (t >= 2 ? 1 : 0);
    need3 = (t >= 3) ? 1 : 0;
    for (i = 0; i < t; i++)
        while (need2 > 0 && f[i] != 0 && f[i] % 2 == 0) { f[i] /= 2; need2--; }
    for (i = 0; i < t; i++)
        while (need3 > 0 && f[i] != 0 && f[i] % 3 == 0) { f[i] /= 3; need3--; }
    for (i = 0; i < t; i++) r *= f[i];
    return r;
}

static seq_t *A633_T[5];
static seq_t *A633_B;
static idx_t A633_M = 0;

static void A633_build(idx_t N) {
    idx_t k, w;
    int j, t;
    for (j = 0; j < 5; j++) A633_T[j] = A633_alloc_zero(N + 1);
    A633_B = A633_alloc_zero(N + 1);
    A633_T[0][0] = 1;
    A633_B[0] = 1;
    for (k = 1; k <= N; k++) {
        seq_t m[5];
        A633_B[k] = A633_T[0][k - 1] + A633_T[1][k - 1] + A633_T[2][k - 1] + A633_T[3][k - 1];
        m[0] = 1;
        for (t = 1; t <= 4; t++) m[t] = A633_mchoose(A633_B[k], t);
        for (w = N; w >= k; w--) {
            for (j = 4; j >= 1; j--) {
                seq_t s = 0;
                for (t = 1; t <= j && (idx_t)t * k <= w; t++)
                    s += m[t] * A633_T[j - t][w - (idx_t)t * k];
                A633_T[j][w] += s;
            }
        }
    }
    A633_M = N;
}

static seq_t A000633_a(idx_t n) {
    if (n < 4) return 0;
    if (n > A633_M) {
        idx_t N = 2 * A633_M;
        if (N < 64) N = 64;
        if (N < n) N = n;
        A633_build(N);
    }
    return A633_T[4][n];
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    return A000633_a(n - 1);
}
