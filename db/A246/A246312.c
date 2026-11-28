/*
 * A246312  Decimal expansion of a constant related to identity matched trees.
 * https://oeis.org/A246312
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   constant = 1/rho, where rho = exp(-1-R(rho))/2 and R(x) =
 *            Sum_{j>=2} (-1)^(j+1)*(2/j)*A(x^j), with A(x) =
 *            x*Prod_{k>=1}(1+x^k)^(2*a(k)) (the g.f. of A005753, so A(rho) =
 *            1/2). Computed by fixed-point bignum iteration. a(n) is the n-th
 *            decimal digit of 1/rho (a(1) = 5)
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <string.h>

typedef uint32_t u32;
typedef uint64_t u64;

#define TMPSZ 8192
#define MAXW 128
static u32 g_tmp[TMPSZ];
static int g_F, g_W;

static void mulfull(u32 *r, const u32 *a, int na, const u32 *b, int nb) {
    int i, j;
    for (i = 0; i < na + nb; i++) r[i] = 0;
    for (i = 0; i < na; i++) {
        u64 c = 0, ai = a[i];
        if (!ai) continue;
        for (j = 0; j < nb; j++) {
            u64 t = ai * b[j] + r[i + j] + c;
            r[i + j] = (u32)t;
            c = t >> 32;
        }
        r[i + nb] = (u32)c;
    }
}

/* integer bignum helpers (n limbs, truncated) */
static void ib_mul(u32 *r, const u32 *a, const u32 *b, int n) {
    int i, j;
    for (i = 0; i < n; i++) r[i] = 0;
    for (i = 0; i < n; i++) {
        u64 c = 0, ai = a[i];
        if (!ai) continue;
        for (j = 0; i + j < n; j++) {
            u64 t = ai * b[j] + r[i + j] + c;
            r[i + j] = (u32)t;
            c = t >> 32;
        }
    }
}
static void ib_add(u32 *a, const u32 *b, int n) {
    u64 c = 0;
    int i;
    for (i = 0; i < n; i++) {
        u64 t = (u64)a[i] + b[i] + c;
        a[i] = (u32)t;
        c = t >> 32;
    }
}
static void ib_sub(u32 *a, const u32 *b, int n) {
    int64_t br = 0;
    int i;
    for (i = 0; i < n; i++) {
        int64_t t = (int64_t)a[i] - (int64_t)b[i] - br;
        if (t < 0) { t += ((int64_t)1 << 32); br = 1; } else br = 0;
        a[i] = (u32)t;
    }
}
static void ib_muladd_small(u32 *acc, const u32 *a, u32 s, int n) {
    u64 c = 0;
    int i;
    for (i = 0; i < n; i++) {
        u64 t = (u64)a[i] * s + acc[i] + c;
        acc[i] = (u32)t;
        c = t >> 32;
    }
}
static void ib_divsmall(u32 *a, u32 d, int n) {
    u64 rem = 0;
    int i;
    for (i = n - 1; i >= 0; i--) {
        u64 cur = (rem << 32) | a[i];
        a[i] = (u32)(cur / d);
        rem = cur % d;
    }
}

/* fixed point (W limbs, F fractional) */
static void fmul(u32 *r, const u32 *a, const u32 *b) {
    int i;
    mulfull(g_tmp, a, g_W, b, g_W);
    for (i = 0; i < g_W; i++) r[i] = g_tmp[g_F + i];
}
static void shr_w(u32 *a, int s) {
    int i;
    for (i = 0; i < g_W; i++)
        a[i] = (a[i] >> s) | (i + 1 < g_W ? (a[i + 1] << (32 - s)) : 0);
}
static int zero_w(const u32 *a) {
    int i;
    for (i = 0; i < g_W; i++) if (a[i]) return 0;
    return 1;
}
static int cmp_w(const u32 *a, const u32 *b) {
    int i;
    for (i = g_W - 1; i >= 0; i--) {
        if (a[i] > b[i]) return 1;
        if (a[i] < b[i]) return -1;
    }
    return 0;
}

static void fexp(u32 *r, const u32 *u, int neg) {
    u32 t[MAXW], term[MAXW], pos[MAXW], ng[MAXW], tmp[MAXW];
    int i, W = g_W, F = g_F;
    for (i = 0; i < W; i++) { t[i] = u[i]; term[i] = 0; ng[i] = 0; }
    shr_w(t, 10);
    term[F] = 1;
    for (i = 0; i < W; i++) pos[i] = term[i];
    for (i = 1; i < 200000; i++) {
        int k;
        fmul(tmp, term, t);
        for (k = 0; k < W; k++) term[k] = tmp[k];
        ib_divsmall(term, (u32)i, W);
        if (zero_w(term)) break;
        if (neg && (i & 1)) ib_add(ng, term, W); else ib_add(pos, term, W);
    }
    for (i = 0; i < W; i++) r[i] = pos[i];
    if (neg) ib_sub(r, ng, W);
    for (i = 0; i < 10; i++) {
        int k;
        fmul(tmp, r, r);
        for (k = 0; k < W; k++) r[k] = tmp[k];
    }
}

static int g_N, g_AL, g_bits, g_T;
static u32 *g_A, *g_V;

/* u = 1 + R(rho) */
static void compute_u(u32 *u, const u32 *rho) {
    u32 x[MAXW], pos[MAXW], ng[MAXW], A[MAXW], tmp[MAXW];
    int W = g_W, F = g_F, T = g_T, AL = g_AL, i, j, k;
    for (i = 0; i < W; i++) { x[i] = rho[i]; pos[i] = 0; ng[i] = 0; }
    for (j = 2; j <= g_N; j++) {
        int K;
        fmul(tmp, x, rho);
        for (i = 0; i < W; i++) x[i] = tmp[i];
        if (zero_w(x)) break;
        K = (int)(((long long)g_bits * 43) / (100LL * (j - 1))) + 3;
        if (K > g_N) K = g_N;
        for (i = 0; i < T; i++) g_V[i] = 0;
        for (k = K; k >= 1; k--) {
            int na = F + (3 * k) / 32 + 3;
            u64 c = 0;
            if (na > T) na = T;
            mulfull(g_tmp, g_V, na, x, F);
            for (i = 0; i < na; i++) g_V[i] = g_tmp[F + i];
            {
                const u32 *ak = g_A + (size_t)(k - 1) * AL;
                for (i = 0; i < AL; i++) {
                    u64 t = (u64)g_V[F + i] + ak[i] + c;
                    g_V[F + i] = (u32)t;
                    c = t >> 32;
                }
            }
        }
        mulfull(g_tmp, g_V, F + 3, x, F);
        for (i = 0; i < W; i++) A[i] = g_tmp[F + i];
        ib_add(A, A, W);
        ib_divsmall(A, (u32)j, W);
        if (j & 1) ib_add(pos, A, W); else ib_add(ng, A, W);
    }
    /* R = pos - ng (negative); u = 1 - (ng - pos) */
    {
        u32 one[MAXW];
        for (i = 0; i < W; i++) one[i] = 0;
        one[F] = 1;
        if (cmp_w(ng, pos) >= 0) {
            ib_sub(ng, pos, W);
            ib_sub(one, ng, W);
        } else {
            ib_sub(pos, ng, W);
            ib_add(one, pos, W);
        }
        for (i = 0; i < W; i++) u[i] = one[i];
    }
}

static unsigned char *g_dig = NULL;
static int g_cnt = 0;

static void compute_digits(int D) {
    int F, W, N, AL, m, i, d, it;
    u32 *Bv, *Cv, *Ev, *t, *acc;
    u32 rho[MAXW], u[MAXW], e[MAXW], nr[MAXW];
    if (D > 1000) D = 1000;
    F = (int)((D * 3322LL / 1000 + 64) / 32) + 3;
    W = F + 1;
    g_F = F; g_W = W;
    g_bits = 32 * F;
    N = (int)((long long)g_bits * 43 / 100) + 6;
    AL = (N * 3) / 32 + 4;
    g_N = N; g_AL = AL; g_T = F + AL;

    Bv = (u32 *)calloc((size_t)N * AL, sizeof(u32));
    Cv = (u32 *)calloc((size_t)N * AL, sizeof(u32));
    Ev = (u32 *)calloc((size_t)N * AL, sizeof(u32));
    t = (u32 *)calloc((size_t)AL, sizeof(u32));
    acc = (u32 *)calloc((size_t)AL, sizeof(u32));
    g_V = (u32 *)calloc((size_t)g_T + 4, sizeof(u32));
    Bv[0] = 1;
    for (m = 1; m < N; m++) {
        u32 *c = Cv + (size_t)m * AL, *ee = Ev + (size_t)m * AL;
        for (i = 0; i < AL; i++) c[i] = Bv[(size_t)(m - 1) * AL + i];
        if ((m & 1) == 0) ib_sub(c, Bv + (size_t)(m / 2 - 1) * AL, AL);
        ib_add(c, c, AL);
        for (d = 1; d <= m; d++)
            if (m % d == 0) ib_muladd_small(ee, Cv + (size_t)d * AL, (u32)d, AL);
        for (i = 0; i < AL; i++) acc[i] = 0;
        for (i = 1; i <= m; i++) {
            ib_mul(t, Ev + (size_t)i * AL, Bv + (size_t)(m - i) * AL, AL);
            ib_add(acc, t, AL);
        }
        ib_divsmall(acc, (u32)m, AL);
        for (i = 0; i < AL; i++) Bv[(size_t)m * AL + i] = acc[i];
    }
    g_A = Bv; /* a(k) = Bv[k-1] */

    for (i = 0; i < W; i++) rho[i] = 0;
    rho[F - 1] = 816043786u; /* 0.19 */
    for (i = 0; i < W; i++) u[i] = 0;
    for (it = 0; it < 800; it++) {
        int small = 1;
        compute_u(u, rho);
        fexp(e, u, 1);
        for (i = 0; i < W; i++) nr[i] = e[i];
        shr_w(nr, 1);
        {
            u32 df[MAXW];
            for (i = 0; i < W; i++) df[i] = nr[i];
            if (cmp_w(nr, rho) >= 0) ib_sub(df, rho, W);
            else { for (i = 0; i < W; i++) df[i] = rho[i]; ib_sub(df, nr, W); }
            for (i = 3; i < W; i++) if (df[i]) { small = 0; break; }
        }
        for (i = 0; i < W; i++) rho[i] = nr[i];
        if (small) break;
    }
    fexp(e, u, 0);
    ib_add(e, e, W);

    free(g_dig);
    g_cnt = D - 8;
    g_dig = (unsigned char *)malloc((size_t)g_cnt + 1);
    g_dig[0] = (unsigned char)e[F];
    for (d = 1; d < g_cnt; d++) {
        u64 carry = 0;
        for (i = 0; i < F; i++) {
            u64 tt = (u64)e[i] * 10 + carry;
            e[i] = (u32)tt;
            carry = tt >> 32;
        }
        g_dig[d] = (unsigned char)carry;
    }
    free(Bv); free(Cv); free(Ev); free(t); free(acc); free(g_V);
    g_A = NULL; g_V = NULL;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (g_dig == NULL || (long long)n > g_cnt) {
        long long base = (long long)n > 120 ? (long long)n : 120;
        compute_digits((int)(base + 12));
    }
    if ((long long)n > g_cnt) return 0;
    return (seq_t)g_dig[n - 1];
}
