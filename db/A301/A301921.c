/*
 * A301921  Expansion of e.g.f. 1/(1 - (exp(x) - 1)/(1 - (exp(x) - 1)^2/(1 -
 *          (exp(x) - 1)^3/(1 - ...)))), a continued fraction.
 * https://oeis.org/A301921
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} Stirling2(n,k)*A005169(k)*k!
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 10, u64 n <= 16, u128 n <= 28,
 *            big any n
 * Validated: full, pass, 301 terms through n = 300 (2026-11-26)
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
    seq_t *S = A005169_alloc_zero(n + 2);
    S[0] = 1;
    for (idx_t m = 1; m <= n; m++) {
        for (idx_t k = m; k >= 1; k--) {
            S[k] = S[k] * (seq_t)k + S[k - 1];
        }
        S[0] = 0;
    }
    seq_t total = 0;
    seq_t fact = 1;
    for (idx_t k = 0; k <= n; k++) {
        if (k > 0) fact = fact * (seq_t)k;
        total += S[k] * A005169_a(k) * fact;
    }
    A005169_release(S, n + 2);
    return total;
}
