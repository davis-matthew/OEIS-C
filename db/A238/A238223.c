/*
 * A238223  Decimal expansion of a constant related to A088716.
 * https://oeis.org/A238223
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   digits of c = lim_{n->oo} A088716(n)/(n!*n^2). b(n) =
 *            A088716(n)/n! satisfies b(0) = 1, b(n) = Sum_{k=1..n}
 *            b(k-1)*b(n-k)/binomial(n,k). The code evaluates b(n) in
 *            multiprecision fixed point and applies Richardson extrapolation
 *            in 1/n to b(n)/n^2 at n = N..N+K with N = 8K. N is much larger
 *            than K...
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 106 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint32_t fx_u32;
typedef uint64_t fx_u64;

/* r = a*b (fixed point, F fractional limbs, L limbs), truncated product */
static void fx_mul(fx_u32 *r, const fx_u32 *a, const fx_u32 *b, int L, int F, fx_u32 *tmp)
{
    int lo = F - 3;
    if (lo < 0) lo = 0;
    memset(tmp, 0, sizeof(fx_u32) * (size_t)(2 * L));
    for (int i = 0; i < L; i++) {
        fx_u64 ai = a[i];
        if (!ai) continue;
        int js = lo - i;
        if (js < 0) js = 0;
        fx_u64 carry = 0;
        for (int j = js; j < L; j++) {
            fx_u64 cur = (fx_u64)tmp[i + j] + ai * b[j] + carry;
            tmp[i + j] = (fx_u32)cur;
            carry = cur >> 32;
        }
        tmp[i + L] = (fx_u32)carry;
    }
    for (int i = 0; i < L; i++) r[i] = tmp[F + i];
}

static void fx_mul_small(fx_u32 *a, int L, fx_u32 m)
{
    fx_u64 carry = 0;
    for (int i = 0; i < L; i++) {
        fx_u64 cur = (fx_u64)a[i] * m + carry;
        a[i] = (fx_u32)cur;
        carry = cur >> 32;
    }
}

static void fx_div_small(fx_u32 *a, int L, fx_u32 d)
{
    fx_u64 rem = 0;
    for (int i = L - 1; i >= 0; i--) {
        fx_u64 cur = (rem << 32) | a[i];
        a[i] = (fx_u32)(cur / d);
        rem = cur % d;
    }
}

static void fx_add(fx_u32 *a, const fx_u32 *b, int L)
{
    fx_u64 carry = 0;
    for (int i = 0; i < L; i++) {
        fx_u64 cur = (fx_u64)a[i] + b[i] + carry;
        a[i] = (fx_u32)cur;
        carry = cur >> 32;
    }
}

static void fx_sub(fx_u32 *a, const fx_u32 *b, int L)
{
    fx_u64 borrow = 0;
    for (int i = 0; i < L; i++) {
        fx_u64 cur = (fx_u64)a[i] - b[i] - borrow;
        a[i] = (fx_u32)cur;
        borrow = (cur >> 32) & 1;
    }
}

static unsigned char *g_digs = NULL;
static int g_ndig = 0;

static void compute_digits(int Dp)
{
    int K = (9 * Dp + 9) / 10;
    int N = 8 * K;
    int M = N + K + 1;
    int digits = Dp + (K * 169) / 100 + 30;
    int bits = (digits * 3322) / 1000 + 64;
    int F = bits / 32 + 1;
    int L = F + 2;
    size_t LL = (size_t)L;
    int WH = M / 2 + 2;

    fx_u32 *b = (fx_u32 *)calloc((size_t)M * LL, sizeof(fx_u32));
    fx_u32 *w = (fx_u32 *)calloc((size_t)WH * LL, sizeof(fx_u32));
    fx_u32 *P = (fx_u32 *)calloc(LL, sizeof(fx_u32));
    fx_u32 *Q = (fx_u32 *)calloc(LL, sizeof(fx_u32));
    fx_u32 *S = (fx_u32 *)calloc(LL, sizeof(fx_u32));
    fx_u32 *ws = (fx_u32 *)calloc(LL, sizeof(fx_u32));
    fx_u32 *tmp = (fx_u32 *)calloc(2 * LL, sizeof(fx_u32));
    fx_u32 *T = (fx_u32 *)calloc((size_t)(K + 1) * LL, sizeof(fx_u32));
    fx_u32 *t1 = (fx_u32 *)calloc(LL, sizeof(fx_u32));
    unsigned char *digs = (unsigned char *)malloc((size_t)Dp);
    if (!b || !w || !P || !Q || !S || !ws || !tmp || !T || !t1 || !digs) exit(1);

    b[F] = 1; /* b(0) = 1 */
    for (int n = 1; n < M; n++) {
        int h = (n + 1) / 2;
        /* w[k] = 1/binomial(n,k), k = 0..h */
        memset(w, 0, sizeof(fx_u32) * LL);
        w[F] = 1;
        for (int k = 1; k <= h; k++) {
            fx_u32 *cu = w + (size_t)k * LL;
            memcpy(cu, w + (size_t)(k - 1) * LL, sizeof(fx_u32) * LL);
            fx_mul_small(cu, L, (fx_u32)k);
            fx_div_small(cu, L, (fx_u32)(n - k + 1));
        }
        memset(S, 0, sizeof(fx_u32) * LL);
        for (int k = 1; k <= h; k++) {
            int j = n + 1 - k;
            fx_mul(P, b + (size_t)(k - 1) * LL, b + (size_t)(n - k) * LL, L, F, tmp);
            memcpy(ws, w + (size_t)k * LL, sizeof(fx_u32) * LL);
            if (k < j) fx_add(ws, w + (size_t)(k - 1) * LL, L); /* 1/C(n,j) = w[k-1] */
            fx_mul(Q, P, ws, L, F, tmp);
            fx_add(S, Q, L);
        }
        memcpy(b + (size_t)n * LL, S, sizeof(fx_u32) * LL);
    }

    /* s(n) = b(n)/n^2 for n = N..N+K */
    for (int i = 0; i <= K; i++) {
        fx_u32 *t = T + (size_t)i * LL;
        int n = N + i;
        memcpy(t, b + (size_t)n * LL, sizeof(fx_u32) * LL);
        fx_div_small(t, L, (fx_u32)n);
        fx_div_small(t, L, (fx_u32)n);
    }
    /* Richardson: T_m(n) = ((n+m) T_{m-1}(n+1) - n T_{m-1}(n)) / m */
    for (int m = 1; m <= K; m++) {
        for (int i = 0; i + m <= K; i++) {
            int n = N + i;
            fx_u32 *ta = T + (size_t)i * LL;
            fx_u32 *tb = T + (size_t)(i + 1) * LL;
            memcpy(t1, tb, sizeof(fx_u32) * LL);
            fx_mul_small(t1, L, (fx_u32)(n + m));
            fx_mul_small(ta, L, (fx_u32)n);
            fx_sub(t1, ta, L);
            fx_div_small(t1, L, (fx_u32)m);
            memcpy(ta, t1, sizeof(fx_u32) * LL);
        }
    }

    fx_u32 *c = T;
    c[F] = 0;
    c[F + 1] = 0;
    for (int t = 0; t < Dp; t++) {
        fx_mul_small(c, L, 10);
        digs[t] = (unsigned char)(c[F] % 10);
        c[F] = 0;
        c[F + 1] = 0;
    }

    free(b); free(w); free(P); free(Q); free(S); free(ws);
    free(tmp); free(T); free(t1);
    if (g_digs) free(g_digs);
    g_digs = digs;
    g_ndig = Dp - 25;
}

seq_t a(idx_t n)
{
    if (g_digs == NULL || (unsigned long long)n >= (unsigned long long)g_ndig) {
        int Dp = (int)n + 40;
        if (Dp < 140) Dp = 140;
        compute_digits(Dp);
    }
    return (seq_t)g_digs[(int)n];
}
