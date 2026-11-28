/*
 * A380547  Decimal expansion of the absolute value of the sum of the
 *          Dirichlet L-series A000035 at s=1/2.
 * https://oeis.org/A380547
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th decimal digit of |Sum_{n>=1} A000035(n)/sqrt(n)| =
 *            |(1-2^(-1/2))*zeta(1/2)| = eta(1/2)/sqrt(2), where eta(1/2) =
 *            Sum_{k>=0} (-1)^k/sqrt(k+1) is computed with Borwein's
 *            accelerated alternating-series algorithm in multi-limb
 *            fixed-point arithmetic
 * Range:     u8 n <= 88, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 89 terms through n = 88 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef uint32_t A380547_u32;
static int A380547_F, A380547_L;
static uint64_t *A380547_tmp;

static void A380547_zero(A380547_u32 *a) { memset(a, 0, sizeof(A380547_u32) * (size_t)A380547_L); }
static void A380547_set_int(A380547_u32 *a, A380547_u32 v) { A380547_zero(a); a[A380547_F] = v; }
static void A380547_copy(A380547_u32 *r, const A380547_u32 *a) { memcpy(r, a, sizeof(A380547_u32) * (size_t)A380547_L); }

static void A380547_set_double(A380547_u32 *a, double d)
{
    int F = A380547_F, j;
    double ip = floor(d), f = d - ip;
    A380547_zero(a);
    a[F] = (A380547_u32)ip;
    for (j = F - 1; j >= F - 3 && j >= 0; j--) {
        A380547_u32 l;
        f *= 4294967296.0;
        l = (A380547_u32)f;
        a[j] = l;
        f -= (double)l;
    }
}

static double A380547_to_double(const A380547_u32 *a)
{
    int F = A380547_F, j;
    double d = 0.0, sc = 1.0;
    for (j = F + 1; j >= F - 3 && j >= 0; j--) {
        if (j == F + 1) sc = 4294967296.0; else if (j == F) sc = 1.0; else sc /= 4294967296.0;
        d += (double)a[j] * sc;
    }
    return d;
}

static void A380547_mul(A380547_u32 *r, const A380547_u32 *a, const A380547_u32 *b)
{
    int L = A380547_L, F = A380547_F, i, j;
    uint64_t *t = A380547_tmp;
    memset(t, 0, sizeof(uint64_t) * (size_t)(2 * L));
    for (i = 0; i < L; i++) {
        uint64_t c = 0, ai = a[i];
        if (!ai) continue;
        for (j = 0; j < L; j++) {
            uint64_t v = ai * b[j] + t[i + j] + c;
            t[i + j] = v & 0xFFFFFFFFu;
            c = v >> 32;
        }
        t[i + L] += c;
    }
    for (j = 0; j < L; j++) r[j] = (A380547_u32)t[F + j];
}

static void A380547_mul_small(A380547_u32 *a, A380547_u32 k)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < A380547_L; i++) {
        uint64_t v = (uint64_t)a[i] * k + c;
        a[i] = (A380547_u32)v;
        c = v >> 32;
    }
}

static void A380547_div_small(A380547_u32 *a, A380547_u32 k)
{
    uint64_t rem = 0;
    int i;
    for (i = A380547_L - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | a[i];
        a[i] = (A380547_u32)(cur / k);
        rem = cur % k;
    }
}

static void A380547_add(A380547_u32 *a, const A380547_u32 *b)
{
    uint64_t c = 0;
    int i;
    for (i = 0; i < A380547_L; i++) {
        uint64_t v = (uint64_t)a[i] + b[i] + c;
        a[i] = (A380547_u32)v;
        c = v >> 32;
    }
}

static void A380547_sub(A380547_u32 *a, const A380547_u32 *b)
{
    int64_t br = 0;
    int i;
    for (i = 0; i < A380547_L; i++) {
        int64_t v = (int64_t)a[i] - (int64_t)b[i] - br;
        if (v < 0) { v += 4294967296LL; br = 1; } else br = 0;
        a[i] = (A380547_u32)v;
    }
}

static int A380547_iters(void)
{
    int bits = 32 * A380547_F, b, it = 0;
    for (b = 40; b < bits; b *= 2) it++;
    return it + 2;
}

/* y = 1/sqrt(m) */
static void A380547_invsqrt(A380547_u32 *y, A380547_u32 m, A380547_u32 *w1, A380547_u32 *w2)
{
    int it = A380547_iters(), q;
    if (m == 1) { A380547_set_int(y, 1); return; }
    A380547_set_double(y, 1.0 / sqrt((double)m));
    for (q = 0; q < it; q++) {
        A380547_mul(w1, y, y);
        A380547_mul_small(w1, m);
        A380547_set_int(w2, 3);
        A380547_sub(w2, w1);
        A380547_mul(w1, y, w2);
        A380547_div_small(w1, 2);
        A380547_copy(y, w1);
    }
}

static void A380547_recip(A380547_u32 *y, const A380547_u32 *x, A380547_u32 *w1, A380547_u32 *w2)
{
    int it = A380547_iters(), q;
    A380547_set_double(y, 1.0 / A380547_to_double(x));
    for (q = 0; q < it; q++) {
        A380547_mul(w1, x, y);
        A380547_set_int(w2, 2);
        A380547_sub(w2, w1);
        A380547_mul(w1, y, w2);
        A380547_copy(y, w1);
    }
}

static unsigned char *A380547_cache = 0;
static idx_t A380547_cached = 0;

static void A380547_compute(idx_t D)
{
    int N, F, L, p, i, k;
    double dd = (double)D + 25.0;
    A380547_u32 *S, *Tot, *pre, *R, *y, *term, *pos, *neg, *inv, *eta, *x, *w1, *w2;
    size_t Ls;
    unsigned char *out;

    F = (int)((dd * 3.3219281 + 96.0) / 32.0) + 3;
    L = F + 2;
    N = (int)(dd / 0.7655) + 10;
    A380547_F = F; A380547_L = L; Ls = (size_t)L;
    A380547_tmp = (uint64_t *)malloc(sizeof(uint64_t) * 2 * Ls);
    S = (A380547_u32 *)calloc((size_t)(N + 1) * Ls, sizeof(A380547_u32));
    Tot = (A380547_u32 *)calloc(Ls * 12, sizeof(A380547_u32));
    pre = Tot + Ls; R = pre + Ls; y = R + Ls; term = y + Ls; pos = term + Ls;
    neg = pos + Ls; inv = neg + Ls; eta = inv + Ls; x = eta + Ls; w1 = x + Ls; w2 = w1 + Ls;

    /* S_i proportional to (N+i-1)! 4^i / ((N-i)! (2i)!);
       S_{i+1}/S_i = 2(N+i)(N-i)/((2i+1)(i+1)). Normalize peak to 1. */
    p = N;
    for (i = 0; i < N; i++) {
        double r = 2.0 * (double)(N + i) * (double)(N - i) / ((2.0 * i + 1.0) * (i + 1.0));
        if (r <= 1.0) { p = i; break; }
    }
    A380547_set_int(S + (size_t)p * Ls, 1);
    for (i = p; i < N; i++) {
        A380547_u32 *s = S + (size_t)(i + 1) * Ls;
        A380547_copy(s, S + (size_t)i * Ls);
        A380547_mul_small(s, (A380547_u32)(2 * (N + i)));
        A380547_div_small(s, (A380547_u32)(2 * i + 1));
        A380547_mul_small(s, (A380547_u32)(N - i));
        A380547_div_small(s, (A380547_u32)(i + 1));
    }
    for (i = p; i > 0; i--) {
        A380547_u32 *s = S + (size_t)(i - 1) * Ls;
        A380547_copy(s, S + (size_t)i * Ls);
        A380547_mul_small(s, (A380547_u32)(2 * i - 1));
        A380547_mul_small(s, (A380547_u32)i);
        A380547_div_small(s, (A380547_u32)(2 * (N + i - 1)));
        A380547_div_small(s, (A380547_u32)(N - i + 1));
    }
    A380547_zero(Tot);
    for (i = 0; i <= N; i++) A380547_add(Tot, S + (size_t)i * Ls);

    A380547_zero(pre); A380547_zero(pos); A380547_zero(neg);
    for (k = 0; k < N; k++) {
        A380547_add(pre, S + (size_t)k * Ls);
        A380547_copy(R, Tot);
        A380547_sub(R, pre);
        A380547_invsqrt(y, (A380547_u32)(k + 1), w1, w2);
        A380547_mul(term, R, y);
        if (k & 1) A380547_add(neg, term); else A380547_add(pos, term);
    }
    A380547_sub(pos, neg);
    A380547_recip(inv, Tot, w1, w2);
    A380547_mul(eta, pos, inv);
    A380547_invsqrt(y, 2, w1, w2);
    A380547_mul(x, eta, y);

    out = (unsigned char *)malloc((size_t)D + 1);
    for (i = 0; i < (int)D; i++) {
        x[F] = 0; x[F + 1] = 0;
        A380547_mul_small(x, 10);
        out[i] = (unsigned char)x[F];
    }
    free(A380547_cache);
    A380547_cache = out;
    A380547_cached = D;
    free(A380547_tmp);
    free(S);
    free(Tot);
}

seq_t a(idx_t n)
{
    if (n >= A380547_cached) {
        idx_t D = 2 * n + 64;
        if (D < 160) D = 160;
        A380547_compute(D);
    }
    return (seq_t)A380547_cache[n];
}
