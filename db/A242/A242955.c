/*
 * A242955  Decimal expansion of the constant c = lim f(n)*n^(3/2)/rho^n where
 *          f(n) = A214833(n) is the number of arithmetic formulas for n, and
 *          rho = A242970.
 * https://oeis.org/A242955
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons, more
 * Formula:   with F(x)=Sum_{n>=1} A214833(n)x^n, F = x + F^2 + H(x), where
 *            H(x) = Sum_{n>=4} (Sum_{d|n,1<d<n} f(d)f(n/d)) x^n. The
 *            singularity r=1/rho solves F(r)=1/2, i.e. r + H(r) = 1/4, so r
 *            is found by Newton's method. Then c = sqrt( r*(1+H'(r)) / (4*Pi)
 *            ), computed in big fixed-point arithmetic (exact in...
 * Range:     u8 n <= 30, u16 n <= 30, u32 n <= 30, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef uint32_t c242955_limb;

static int c242955_FL, c242955_K;
static c242955_limb *c242955_tmp;

static int c242955_tr(const c242955_limb *a, int n)
{
    while (n > 0 && a[n - 1] == 0) n--;
    return n;
}

static void c242955_muladd(c242955_limb *acc, const c242955_limb *a, int la,
                           const c242955_limb *b, int lb)
{
    for (int i = 0; i < la; i++) {
        uint64_t ai = a[i], carry = 0, t;
        if (!ai) continue;
        for (int j = 0; j < lb; j++) {
            t = ai * b[j] + acc[i + j] + carry;
            acc[i + j] = (c242955_limb)t;
            carry = t >> 32;
        }
        int k = i + lb;
        while (carry) {
            t = (uint64_t)acc[k] + carry;
            acc[k] = (c242955_limb)t;
            carry = t >> 32;
            k++;
        }
    }
}

static void c242955_fpmul(c242955_limb *res, const c242955_limb *a, const c242955_limb *b)
{
    int K = c242955_K, FL = c242955_FL;
    int la = c242955_tr(a, K), lb = c242955_tr(b, K);
    memset(c242955_tmp, 0, sizeof(c242955_limb) * (size_t)(2 * K + 4));
    if (la && lb) c242955_muladd(c242955_tmp, a, la, b, lb);
    for (int i = 0; i < K; i++) res[i] = c242955_tmp[FL + i];
}

static int c242955_cmp(const c242955_limb *a, const c242955_limb *b, int n)
{
    for (int i = n - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}

static void c242955_add(c242955_limb *res, const c242955_limb *a, const c242955_limb *b)
{
    uint64_t carry = 0;
    for (int i = 0; i < c242955_K; i++) {
        uint64_t t = (uint64_t)a[i] + b[i] + carry;
        res[i] = (c242955_limb)t;
        carry = t >> 32;
    }
}

static void c242955_sub(c242955_limb *res, const c242955_limb *a, const c242955_limb *b)
{
    int64_t borrow = 0;
    for (int i = 0; i < c242955_K; i++) {
        int64_t t = (int64_t)a[i] - (int64_t)b[i] - borrow;
        if (t < 0) { t += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
        res[i] = (c242955_limb)t;
    }
}

static void c242955_divsmall(c242955_limb *a, uint32_t u)
{
    uint64_t rem = 0;
    for (int i = c242955_K - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | a[i];
        a[i] = (c242955_limb)(cur / u);
        rem = cur % u;
    }
}

static void c242955_mulsmall(c242955_limb *a, int n, uint32_t u)
{
    uint64_t carry = 0;
    for (int i = 0; i < n; i++) {
        uint64_t t = (uint64_t)a[i] * u + carry;
        a[i] = (c242955_limb)t;
        carry = t >> 32;
    }
}

/* q = a * 2^(32 FL) / b */
static void c242955_div(c242955_limb *q, const c242955_limb *a, const c242955_limb *b)
{
    int K = c242955_K, FL = c242955_FL;
    c242955_limb *R = (c242955_limb *)calloc((size_t)K + 2, sizeof(c242955_limb));
    c242955_limb *qf = (c242955_limb *)calloc((size_t)K + FL + 2, sizeof(c242955_limb));
    for (long p = 32L * (K + FL) - 1; p >= 0; p--) {
        for (int i = K; i >= 1; i--) R[i] = (R[i] << 1) | (R[i - 1] >> 31);
        R[0] <<= 1;
        if (p >= 32L * FL) {
            long pp = p - 32L * FL;
            R[0] |= (a[pp / 32] >> (pp % 32)) & 1u;
        }
        bool ge = (R[K] != 0) || c242955_cmp(R, b, K) >= 0;
        if (ge) {
            int64_t borrow = 0;
            for (int i = 0; i < K; i++) {
                int64_t t = (int64_t)R[i] - (int64_t)b[i] - borrow;
                if (t < 0) { t += ((int64_t)1 << 32); borrow = 1; } else borrow = 0;
                R[i] = (c242955_limb)t;
            }
            R[K] -= (c242955_limb)borrow;
            qf[p / 32] |= (c242955_limb)1 << (p % 32);
        }
    }
    for (int i = 0; i < K; i++) q[i] = qf[i];
    free(R);
    free(qf);
}

static void c242955_sqrt(c242955_limb *res, const c242955_limb *u)
{
    int K = c242955_K, FL = c242955_FL;
    int SZ = 2 * K + 4;
    c242955_limb *T = (c242955_limb *)calloc((size_t)SZ, sizeof(c242955_limb));
    c242955_limb *cand = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *sq = (c242955_limb *)calloc((size_t)SZ, sizeof(c242955_limb));
    for (int i = 0; i < K; i++) T[FL + i] = u[i];
    for (long bit = 32L * FL - 1; bit >= 0; bit--) {
        cand[bit / 32] |= (c242955_limb)1 << (bit % 32);
        memset(sq, 0, sizeof(c242955_limb) * (size_t)SZ);
        int lc = c242955_tr(cand, K);
        c242955_muladd(sq, cand, lc, cand, lc);
        if (c242955_cmp(sq, T, SZ) > 0) cand[bit / 32] &= ~((c242955_limb)1 << (bit % 32));
    }
    for (int i = 0; i < K; i++) res[i] = cand[i];
    free(T); free(cand); free(sq);
}

static void c242955_arctan_inv(c242955_limb *res, uint32_t k)
{
    int K = c242955_K, FL = c242955_FL;
    c242955_limb *pos = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *neg = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *p = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *t = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    p[FL] = 1;
    c242955_divsmall(p, k);
    for (uint32_t j = 0; c242955_tr(p, K) > 0; j++) {
        memcpy(t, p, sizeof(c242955_limb) * (size_t)K);
        c242955_divsmall(t, 2 * j + 1);
        if (j % 2 == 0) c242955_add(pos, pos, t); else c242955_add(neg, neg, t);
        c242955_divsmall(p, k * k);
    }
    c242955_sub(res, pos, neg);
    free(pos); free(neg); free(p); free(t);
}

static void c242955_eval(c242955_limb *S, c242955_limb **coef, const int *len, int cnt,
                         const c242955_limb *x)
{
    int K = c242955_K, FL = c242955_FL;
    memset(S, 0, sizeof(c242955_limb) * (size_t)K);
    for (int k = cnt - 1; k >= 0; k--) {
        c242955_fpmul(S, S, x);
        uint64_t carry = 0;
        int i = 0;
        for (; i < len[k]; i++) {
            uint64_t t = (uint64_t)S[FL + i] + coef[k][i] + carry;
            S[FL + i] = (c242955_limb)t;
            carry = t >> 32;
        }
        for (int j = FL + i; carry && j < K; j++) {
            uint64_t t = (uint64_t)S[j] + carry;
            S[j] = (c242955_limb)t;
            carry = t >> 32;
        }
    }
}

static char *c242955_digs = NULL;
static long c242955_nd = 0;

static void c242955_compute(long D)
{
    long B = (D * 3322L) / 1000 + 128;
    int FL = (int)(B / 32) + 2;
    int N = (int)B + 64;
    int M = N / 2;
    int fcap = (int)(((long)M * 24) / 10 / 32) + 4;
    int hcap = 2 * fcap + 4;
    c242955_limb **f = (c242955_limb **)calloc((size_t)M + 2, sizeof(c242955_limb *));
    c242955_limb **h = (c242955_limb **)calloc((size_t)N + 2, sizeof(c242955_limb *));
    int *fl = (int *)calloc((size_t)M + 2, sizeof(int));
    int *hl = (int *)calloc((size_t)N + 2, sizeof(int));
    int hmax = 0;
    for (int k = 0; k <= N; k++) {
        h[k] = (c242955_limb *)calloc((size_t)hcap + 2, sizeof(c242955_limb));
        if (k <= M) f[k] = (c242955_limb *)calloc((size_t)fcap + 2, sizeof(c242955_limb));
    }
    for (int k = 1; k <= N; k++) {
        for (int d = 2; d * d <= k; d++) {
            if (k % d == 0) {
                int e = k / d;
                c242955_muladd(h[k], f[d], fl[d], f[e], fl[e]);
                if (e != d) c242955_muladd(h[k], f[d], fl[d], f[e], fl[e]);
            }
        }
        hl[k] = c242955_tr(h[k], hcap + 2);
        if (hl[k] > hmax) hmax = hl[k];
        if (k <= M) {
            if (k == 1) {
                f[1][0] = 1;
            } else {
                for (int i = 0; i < hl[k]; i++) f[k][i] = h[k][i];
                for (int i = 1; i < k; i++)
                    c242955_muladd(f[k], f[i], fl[i], f[k - i], fl[k - i]);
            }
            fl[k] = c242955_tr(f[k], fcap + 2);
        }
    }
    int IL = hmax + 3;
    int K = FL + IL;
    c242955_FL = FL;
    c242955_K = K;
    c242955_tmp = (c242955_limb *)calloc((size_t)(2 * K + 8), sizeof(c242955_limb));

    c242955_limb **pd = (c242955_limb **)calloc((size_t)N + 1, sizeof(c242955_limb *));
    int *pdl = (int *)calloc((size_t)N + 1, sizeof(int));
    for (int k = 0; k < N; k++) {
        pd[k] = (c242955_limb *)calloc((size_t)hcap + 6, sizeof(c242955_limb));
        for (int i = 0; i < hl[k + 1]; i++) pd[k][i] = h[k + 1][i];
        c242955_mulsmall(pd[k], hcap + 4, (uint32_t)(k + 1));
        pdl[k] = c242955_tr(pd[k], hcap + 4);
    }

    c242955_limb *x = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *quarter = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *one = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *H = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *s = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *dd = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *den = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *step = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *Dp = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    quarter[FL - 1] = 0x40000000u;
    memcpy(x, quarter, sizeof(c242955_limb) * (size_t)K);
    one[FL] = 1;

    for (int it = 0; it < 200; it++) {
        c242955_eval(H, h, hl, N + 1, x);
        c242955_add(s, x, H);
        if (c242955_cmp(s, quarter, K) <= 0) break;
        c242955_sub(dd, s, quarter);
        c242955_eval(Dp, pd, pdl, N, x);
        c242955_add(den, Dp, one);
        c242955_div(step, dd, den);
        if (c242955_cmp(step, x, K) >= 0) break;
        c242955_sub(x, x, step);
        if (c242955_tr(step, K) <= 2) break;
    }
    c242955_eval(Dp, pd, pdl, N, x);
    c242955_add(den, Dp, one);
    c242955_limb *t = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_fpmul(t, x, den);

    c242955_limb *a5 = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *a239 = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_limb *pi = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_arctan_inv(a5, 5);
    c242955_arctan_inv(a239, 239);
    c242955_mulsmall(a5, K, 16);
    c242955_mulsmall(a239, K, 4);
    c242955_sub(pi, a5, a239);

    c242955_limb *q = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_div(q, t, pi);
    c242955_divsmall(q, 4);
    c242955_limb *c = (c242955_limb *)calloc((size_t)K, sizeof(c242955_limb));
    c242955_sqrt(c, q);

    char *nd = (char *)malloc((size_t)D + 1);
    c242955_limb *fr = (c242955_limb *)calloc((size_t)FL + 1, sizeof(c242955_limb));
    for (int i = 0; i < FL; i++) fr[i] = c[i];
    for (long j = 0; j < D; j++) {
        uint64_t carry = 0;
        for (int i = 0; i < FL; i++) {
            uint64_t v = (uint64_t)fr[i] * 10 + carry;
            fr[i] = (c242955_limb)v;
            carry = v >> 32;
        }
        nd[j] = (char)carry;
    }
    free(c242955_digs);
    c242955_digs = nd;
    c242955_nd = D;

    free(fr); free(c); free(q); free(pi); free(a239); free(a5); free(t);
    free(Dp); free(step); free(den); free(dd); free(s); free(H); free(one);
    free(quarter); free(x);
    for (int k = 0; k < N; k++) free(pd[k]);
    free(pd); free(pdl);
    free(c242955_tmp);
    for (int k = 0; k <= N; k++) { free(h[k]); if (k <= M) free(f[k]); }
    free(f); free(h); free(fl); free(hl);
}

seq_t a(idx_t n)
{
    if ((long)n >= c242955_nd) {
        long D = 2 * ((long)n + 1);
        if (D < 64) D = 64;
        c242955_compute(D);
    }
    return (seq_t)c242955_digs[n];
}
