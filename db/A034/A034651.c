/*
 * A034651  Theta series of (putative) extremal 3-modular even lattice in
 *          dimension 82.
 * https://oeis.org/A034651
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = [x^n] ( t^41 - 246*t^35*d + 20664*t^29*d^2 -
 *            688800*t^23*d^3 + 8033130*t^17*d^4 - 21542220*t^11*d^5 +
 *            2996280*t^5*d^6 ), t = g.f. of A004016, d = g.f. of A007332
 * Range:     u8 n <= 6, u16 n <= 6, u32 n <= 7, u64 n <= 12, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static long long A004016_chi3(uint64_t d)
{
    uint64_t r = d % 3;
    if (r == 1) return 1;
    if (r == 2) return -1;
    return 0;
}

static seq_t A004016_a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    long long s = 0;
    uint64_t d;
    for (d = 1; d * d <= n; d++) {
        if (n % d == 0) {
            uint64_t e = n / d;
            s += A004016_chi3(d);
            if (e != d) s += A004016_chi3(e);
        }
    }
    seq_t r = (seq_t)(unsigned long long)s;
    return r * 6;
}

static seq_t *A007332_h = NULL;
static idx_t A007332_hlen = 0;

static void A007332_ensure_h(idx_t need) {
    if (A007332_hlen >= need + 1) return;
    idx_t newlen = need + 1;
    if (newlen < 2 * A007332_hlen) newlen = 2 * A007332_hlen;
    if (A007332_h != NULL) mem_free(A007332_h);
    A007332_h = mem_new(seq_t, (size_t)newlen);
    A007332_hlen = newlen;
    for (idx_t j = 0; j * (j + 1) / 2 < newlen; j++) {
        idx_t tj = j * (j + 1) / 2;
        for (idx_t k = 0; tj + 3 * (k * (k + 1) / 2) < newlen; k++) {
            idx_t m = tj + 3 * (k * (k + 1) / 2);
            seq_t t = (seq_t)(long long)(2 * j + 1);
            t *= (seq_t)(long long)(2 * k + 1);
            if ((j + k) & 1) A007332_h[m] -= t;
            else A007332_h[m] += t;
        }
    }
}

static seq_t A007332_a(idx_t n) {
    if (n == 0) return 0;
    idx_t m = n - 1;
    A007332_ensure_h(m);
    seq_t s = 0;
    for (idx_t i = 0; i <= m; i++) {
        s += A007332_h[i] * A007332_h[m - i];
    }
    return s;
}

static seq_t *ser_mul(const seq_t *x, const seq_t *y, size_t N)
{
    seq_t *c = mem_new(seq_t, N);
    for (size_t i = 0; i < N; i++) {
        if (x[i] == 0) continue;
        for (size_t j = 0; i + j < N; j++) {
            c[i + j] += x[i] * y[j];
        }
    }
    return c;
}

static seq_t *A034651_res = NULL;
static size_t A034651_len = 0;

static void A034651_build(size_t N)
{
    seq_t *t = mem_new(seq_t, N);
    seq_t *d = mem_new(seq_t, N);
    for (size_t i = 0; i < N; i++) {
        t[i] = A004016_a((idx_t)i);
        d[i] = A007332_a((idx_t)i);
    }
    /* t^5 */
    seq_t *t2 = ser_mul(t, t, N);
    seq_t *t4 = ser_mul(t2, t2, N);
    seq_t *t5 = ser_mul(t4, t, N);
    seq_t *t6 = ser_mul(t4, t2, N);
    seq_t *tp[7]; /* tp[j] = t^(41-6j) */
    seq_t *cur = t5;
    seq_t *tl[7]; /* index by e: t^(5+6e) */
    tl[0] = t5;
    for (int e = 1; e < 7; e++) {
        tl[e] = ser_mul(tl[e - 1], t6, N);
    }
    (void)cur;
    for (int j = 0; j < 7; j++) tp[j] = tl[6 - j];
    seq_t *dp[7];
    dp[0] = NULL;
    dp[1] = d;
    for (int j = 2; j < 7; j++) dp[j] = ser_mul(dp[j - 1], d, N);

    static const long long coef[7] = {1, 246, 20664, 688800, 8033130, 21542220, 2996280};
    seq_t *res = mem_new(seq_t, N);
    seq_t *negs = mem_new(seq_t, N);
    for (int j = 0; j < 7; j++) {
        seq_t *term = (j == 0) ? tp[0] : ser_mul(tp[j], dp[j], N);
        seq_t cf = (seq_t)coef[j];
        for (size_t i = 0; i < N; i++) {
            if (j % 2 == 0) res[i] += cf * term[i];
            else negs[i] += cf * term[i];
        }
        if (j != 0) mem_free(term);
    }
    for (size_t i = 0; i < N; i++) res[i] -= negs[i];

    mem_free(negs);
    for (int j = 2; j < 7; j++) mem_free(dp[j]);
    for (int e = 0; e < 7; e++) mem_free(tl[e]);
    mem_free(t6);
    mem_free(t4);
    mem_free(t2);
    mem_free(t);
    mem_free(d);

    if (A034651_res != NULL) mem_free(A034651_res);
    A034651_res = res;
    A034651_len = N;
}

seq_t a(idx_t n)
{
    if ((size_t)n >= A034651_len) {
        size_t N = (size_t)n + 1;
        if (N < 2 * A034651_len) N = 2 * A034651_len;
        if (N < 32) N = 32;
        A034651_build(N);
    }
    return A034651_res[(size_t)n];
}
