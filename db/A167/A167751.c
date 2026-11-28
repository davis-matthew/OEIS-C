/*
 * A167751  Diagonal sums of A167749.
 * https://oeis.org/A167751
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   G.f. = 1/(1 - x^2*F(x)), F(x) = g.f. of A005169; so a(0)=1,
 *            a(1)=0, a(n) = Sum_{k=0..n-2} A005169(k)*a(n-2-k)
 * Range:     u8 n <= 11, u16 n <= 19, u32 n <= 34, u64 n <= 34, u128 n <= 34,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 34 (2026-11-21)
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
    if (n == 0) return 1;
    if (n == 1) return 0;
    seq_t *F = A005169_alloc_zero(n + 1);
    for (idx_t k = 0; k + 2 <= n; k++) F[k] = A005169_a(k);
    seq_t *b = A005169_alloc_zero(n + 1);
    b[0] = 1;
    for (idx_t m = 2; m <= n; m++) {
        seq_t s = 0;
        for (idx_t k = 0; k + 2 <= m; k++) s += F[k] * b[m - 2 - k];
        b[m] = s;
    }
    seq_t r = b[n];
    A005169_release(F, n + 1);
    A005169_release(b, n + 1);
    return r;
}
