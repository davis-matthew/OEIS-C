/*
 * A322342  Expansion of e.g.f. 1/(1 - log(1 + x)/(1 - log(1 + x)^2/(1 - log(1
 *          + x)^3/(1 - ...)))), a continued fraction.
 * https://oeis.org/A322342
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = Sum_{k=0..n} Stirling1(n,k)*A005169(k)*k! (signed
 *            Stirling numbers of the first kind)
 * Range:     i8 n <= 4, i16 n <= 7, i32 n <= 11, i64 n <= 18, i128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A005169_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A005169_release(seq_t *v, idx_t len) {
    for (idx_t i = 0; i < len; i++) v[i] = 0;
    mem_free(v);
}

static seq_t *A005169_memo = NULL;
static idx_t A005169_memo_len = 0;

static void A005169_build(idx_t N) {
    idx_t K = 1;
    while (K * (K - 1) / 2 <= N) K++;
    idx_t R = K + 1, W = K + 1;
    seq_t *S = A005169_alloc_zero(R * W);
    seq_t *res = A005169_alloc_zero(N + 1);
    for (idx_t j = 0; j <= N; j++) {
        seq_t *row = S + (j % R) * W;
        row[0] = 0;
        for (idx_t p = 1; p <= K; p++) {
            seq_t f;
            if (p > j) f = 0;
            else if (p == j) f = 1;
            else {
                idx_t c = (p + 1 < K) ? p + 1 : K;
                f = S[((j - p) % R) * W + c];
            }
            row[p] = row[p - 1] + f;
        }
        if (j == 0) res[j] = 1;
        else res[j] = row[1];
    }
    A005169_release(S, R * W);
    if (A005169_memo) A005169_release(A005169_memo, A005169_memo_len);
    A005169_memo = res;
    A005169_memo_len = N + 1;
}

static seq_t A005169_a(idx_t n) {
    if (n >= A005169_memo_len) {
        idx_t N = n;
        if (A005169_memo_len > 0 && 2 * A005169_memo_len > N) N = 2 * A005169_memo_len;
        A005169_build(N);
    }
    return A005169_memo[n];
}

seq_t a(idx_t n) {
    seq_t *row = mem_new(seq_t, (size_t)(n + 1));
    for (idx_t i = 0; i <= n; i++) row[i] = 0;
    row[0] = 1;
    for (idx_t m = 1; m <= n; m++) {
        for (idx_t k = m; k >= 1; k--) {
            row[k] = row[k - 1] - (seq_t)(m - 1) * row[k];
        }
        row[0] = 0;
    }
    seq_t total = 0;
    seq_t fact = 1;
    for (idx_t k = 0; k <= n; k++) {
        if (k > 0) fact *= (seq_t)k;
        total += row[k] * A005169_a(k) * fact;
    }
    for (idx_t i = 0; i <= n; i++) row[i] = 0;
    mem_free(row);
    return total;
}
