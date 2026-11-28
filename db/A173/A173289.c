/*
 * A173289  Partial sums of A000602.
 * https://oeis.org/A173289
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} A000602(i), where A000602(n) counts n-node
 *            unrooted quartic trees (alkanes), computed via centroid-rooted
 *            multiset counting
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 29, u64 n <= 32, u128 n <= 32,
 *            big any n
 * Validated: partial, pass, 33 terms through n = 32 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

/* C(b+j-1, j) for j <= 4 */
static seq_t q602_mc(seq_t b, int j) {
    seq_t f[4];
    int i, used2 = -1;
    seq_t r = 1;
    for (i = 0; i < j; i++) f[i] = b + (seq_t)i;
    if (j >= 3) {
        for (i = 0; i < j; i++) if (f[i] % 3 == 0) { f[i] /= 3; break; }
    }
    if (j == 4) {
        for (i = 0; i < j; i++) if (f[i] % 4 == 0) { f[i] /= 4; used2 = i; break; }
    }
    if (j >= 2) {
        for (i = 0; i < j; i++) if (i != used2 && f[i] % 2 == 0) { f[i] /= 2; break; }
    }
    for (i = 0; i < j; i++) r *= f[i];
    return r;
}

static seq_t *q602_ans = 0;
static idx_t q602_N = 0;

static void q602_build(idx_t N) {
    seq_t *M[5];
    seq_t *ans;
    idx_t t, m, k;
    int j;
    for (k = 0; k < 5; k++) M[k] = mem_new(seq_t, (size_t)(N + 2));
    ans = mem_new(seq_t, (size_t)(N + 2));
    M[0][0] = 1;
    ans[0] = 1;
    if (N >= 1) ans[1] = 1;
    if (N >= 2) ans[2] = 1;
    for (t = 1; 2 * t + 1 <= N; t++) {
        seq_t Rt = M[0][t - 1] + M[1][t - 1] + M[2][t - 1] + M[3][t - 1];
        seq_t c[5];
        for (j = 1; j <= 4; j++) c[j] = q602_mc(Rt, j);
        for (k = 4; k >= 1; k--) {
            idx_t hi = k * t;
            if (hi > N) hi = N;
            for (m = hi; m >= t; m--) {
                seq_t s = 0;
                for (j = 1; (idx_t)j <= k && (idx_t)j * t <= m; j++)
                    s += M[k - j][m - (idx_t)j * t] * c[j];
                M[k][m] += s;
                if (m == 0) break;
            }
        }
        {
            seq_t s = 0;
            for (k = 0; k <= 4; k++) s += M[k][2 * t];
            ans[2 * t + 1] = s;
        }
        if (2 * t + 2 <= N) {
            seq_t s = 0;
            seq_t R2 = M[0][t] + M[1][t] + M[2][t] + M[3][t];
            for (k = 0; k <= 4; k++) s += M[k][2 * t + 1];
            ans[2 * t + 2] = s + q602_mc(R2, 2);
        }
    }
    for (k = 0; k < 5; k++) mem_free(M[k]);
    if (q602_ans) mem_free(q602_ans);
    q602_ans = ans;
    q602_N = N;
}

static seq_t A000602_a(idx_t n) {
    if (q602_ans == 0 || n > q602_N) {
        idx_t N = 2 * q602_N;
        if (N < n) N = n;
        if (N < 64) N = 64;
        q602_build(N);
    }
    return q602_ans[n];
}

seq_t a(idx_t n) {
    seq_t s = 0;
    idx_t i;
    (void)A000602_a(n);
    for (i = 0; i <= n; i++) s += q602_ans[i];
    return s;
}
