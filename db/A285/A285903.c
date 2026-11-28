/*
 * A285903  G.f.: 1 + Sum_{n>=1} a(n)*x^n/(1 - x^n) = 1/(1 - x/(1 - x^2/(1 -
 *          x^3/(1 - x^4/(1 - ...))))).
 * https://oeis.org/A285903
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   Sum_{d|n} a(d) = A005169(n) for n > 0, so a(n) = Sum_{d|n}
 *            mu(n/d)*A005169(d) (Moebius inversion done by a sieve)
 * Range:     u8 n <= 12, u16 n <= 22, u32 n <= 42, u64 n <= 82, u128 n <= 163,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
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

static seq_t *res_tab = NULL;
static idx_t res_len = 0;

seq_t a(idx_t n) {
    if (n >= res_len) {
        idx_t N = n;
        if (res_len > 0 && 2 * res_len > N) N = 2 * res_len;
        A005169_a(N);
        seq_t *b = A005169_alloc_zero(N + 1);
        for (idx_t m = 1; m <= N; m++) b[m] = A005169_memo[m];
        for (idx_t d = 1; d <= N; d++) {
            for (idx_t m = 2 * d; m <= N; m += d) b[m] -= b[d];
        }
        if (res_tab) A005169_release(res_tab, res_len);
        res_tab = b;
        res_len = N + 1;
    }
    return res_tab[n];
}
