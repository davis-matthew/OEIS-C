/*
 * A168451  Self-convolution of A004304, where A004304(n) is the number of
 *          planar tree-rooted maps with n edges.
 * https://oeis.org/A168451
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} b(k)*b(n-k), b = A004304. Equivalently *
 *            a(n) = (1/n)*[t^(n-1)] G'(t)*G(t)^(-n), with G(t) = F(t)^2 and *
 *            F(t) = Sum C(k)*C(k+1)*t^k (Lagrange inversion of A(x) =
 *            x/Series_Reversion(x*F(x)^2)), a(0) = 1. * Fixed-width builds
 *            use only ring operations (no division), via the A004...
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 42,
 *            big any n
 * Validated: full, pass, 841 terms through n = 840 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include "../utils/mem.h"

static int seq_is_wrapping(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 200; i++) x *= 2;
    return x == 0;
}

/* ---- division-free path (exact modulo 2^bits) ---- */
static seq_t *b_memo = NULL;
static idx_t b_len = 0;

static void b_compute(idx_t N)
{
    idx_t i, j, k, m;
    seq_t *C = mem_new(seq_t, N + 2);
    seq_t *F = mem_new(seq_t, N + 1);
    seq_t *y = mem_new(seq_t, N + 1);
    seq_t *S = mem_new(seq_t, N + 1);
    seq_t *row = mem_new(seq_t, N + 1);
    seq_t *nxt = mem_new(seq_t, N + 1);
    seq_t *res = mem_new(seq_t, N + 1);
    seq_t *tmp;
    for (i = 0; i <= N; i++) { S[i] = 0; row[i] = 0; nxt[i] = 0; y[i] = 0; res[i] = 0; }

    C[0] = 1;
    for (m = 0; m <= N; m++) {
        seq_t s = 0;
        for (i = 0; i <= m; i++) s += C[i] * C[m - i];
        C[m + 1] = s;
    }
    for (i = 0; i <= N; i++) F[i] = C[i] * C[i + 1];
    for (j = 1; j <= N; j++) {
        seq_t s = 0;
        for (i = 0; i <= j - 1; i++) s += F[i] * F[j - 1 - i];
        y[j] = s;
    }
    res[0] = F[0];
    for (m = 1; m <= N; m++) row[m] = y[m];
    for (k = 1; k <= N; k++) {
        res[k] = F[k] - S[k];
        for (m = k + 1; m <= N; m++) S[m] += res[k] * row[m];
        if (k < N) {
            for (m = k + 1; m <= N; m++) {
                seq_t s = 0;
                for (j = 1; j <= m - k; j++) s += y[j] * row[m - j];
                nxt[m] = s;
            }
            tmp = row; row = nxt; nxt = tmp;
        }
    }
    mem_free(C); mem_free(F); mem_free(y); mem_free(S);
    mem_free(row); mem_free(nxt);
    if (b_memo) mem_free(b_memo);
    b_memo = res;
    b_len = N + 1;
}

static seq_t a_wrapping(idx_t n)
{
    idx_t k;
    seq_t s = 0;
    if (n >= b_len) {
        idx_t target = n;
        if (b_len > 0 && 2 * b_len > target) target = 2 * b_len;
        if (target < 32) target = 32;
        b_compute(target);
    }
    for (k = 0; k <= n; k++) s += b_memo[k] * b_memo[n - k];
    return s;
}

/* ---- exact arbitrary-precision path (Lagrange inversion) ---- */
static seq_t a_big(idx_t n)
{
    size_t N, i, j, k;
    seq_t *C, *f, *h, *q;
    seq_t res;
    if (n == 0) return 1;
    N = (size_t)n;
    C = mem_new(seq_t, N + 3);
    f = mem_new(seq_t, N + 2);
    h = mem_new(seq_t, N + 1);
    q = mem_new(seq_t, N + 1);

    C[0] = 1;
    for (k = 0; k <= N + 1; k++)
        C[k + 1] = C[k] * (seq_t)(2 * (2 * (idx_t)k + 1)) / (seq_t)(k + 2);
    for (k = 0; k <= N + 1; k++) f[k] = C[k] * C[k + 1];

    for (i = 0; i < N; i++) {
        seq_t s = 0;
        for (j = 0; j <= i; j++) s += f[j] * (seq_t)(i - j + 1) * f[i - j + 1];
        h[i] = s * 2;
    }

    q[0] = 1;
    for (k = 1; k + 1 <= N; k++) {
        seq_t O = 0, E = 0;
        for (j = 1; j <= k; j++) {
            seq_t t = ((seq_t)(2 * n - 1) * (seq_t)j + (seq_t)k) * f[j] * q[k - j];
            if (j & 1) O += t; else E += t;
        }
        q[k] = (O - E) / (seq_t)k;
    }

    {
        seq_t pos = 0, neg = 0;
        for (i = 0; i < N; i++) {
            size_t d = N - 1 - i;
            seq_t t = h[i] * q[d];
            if (d & 1) neg += t; else pos += t;
        }
        res = (pos - neg) / (seq_t)n;
    }

    mem_free(C); mem_free(f); mem_free(h); mem_free(q);
    return res;
}

seq_t a(idx_t n)
{
    if (seq_is_wrapping()) return a_wrapping(n);
    return a_big(n);
}
