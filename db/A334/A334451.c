/*
 * A334451  Decimal expansion of Product_{k>=1} (1 + 1/A002145(k)^5).
 * https://oeis.org/A334451
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th decimal digit of P = Product_{p prime, p == 3 mod 4}
 *            (1 + p^-5). * Let B(s) = Product_{p == 3 mod 4} 1/(1 - p^-s) and
 *            * R(s) = lambda(s)/beta(s), where lambda(s) = (1-2^-s)*zeta(s)
 *            and beta(s) is * Dirichlet's beta function. Then R(s) = B(s)^2 /
 *            B(2s), so * B(s) = sqrt(R(s)*B(2s)) (ta...
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 105 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

static int fxL = 0;               /* limbs: [0] = integer part, rest fraction base 2^32 */
static uint32_t *fx_tmp = NULL;   /* 2*fxL scratch */

static uint32_t *fx_new(void) { return (uint32_t *)calloc((size_t)fxL, sizeof(uint32_t)); }
static void fx_zero(uint32_t *x) { memset(x, 0, (size_t)fxL * sizeof(uint32_t)); }
static void fx_copy(uint32_t *d, const uint32_t *s) { memcpy(d, s, (size_t)fxL * sizeof(uint32_t)); }
static void fx_set_int(uint32_t *x, uint32_t v) { fx_zero(x); x[0] = v; }
static int fx_iszero(const uint32_t *x) {
    for (int i = 0; i < fxL; i++) if (x[i]) return 0;
    return 1;
}
static void fx_add(uint32_t *r, const uint32_t *a, const uint32_t *b) {
    uint64_t c = 0;
    for (int i = fxL - 1; i >= 0; i--) {
        uint64_t t = (uint64_t)a[i] + b[i] + c;
        r[i] = (uint32_t)t; c = t >> 32;
    }
}
static void fx_sub(uint32_t *r, const uint32_t *a, const uint32_t *b) { /* a >= b */
    uint64_t br = 0;
    for (int i = fxL - 1; i >= 0; i--) {
        uint64_t ai = a[i], bi = (uint64_t)b[i] + br;
        r[i] = (uint32_t)(ai - bi);
        br = (ai < bi) ? 1 : 0;
    }
}
static void fx_mul_small(uint32_t *x, uint32_t m) {
    uint64_t c = 0;
    for (int i = fxL - 1; i >= 0; i--) {
        uint64_t t = (uint64_t)x[i] * m + c;
        x[i] = (uint32_t)t; c = t >> 32;
    }
}
static void fx_div_small(uint32_t *x, uint32_t d) {
    uint64_t r = 0;
    for (int i = 0; i < fxL; i++) {
        uint64_t t = (r << 32) | x[i];
        x[i] = (uint32_t)(t / d); r = t % d;
    }
}
static void fx_mul(uint32_t *r, const uint32_t *a, const uint32_t *b) {
    int L = fxL;
    memset(fx_tmp, 0, (size_t)(2 * L) * sizeof(uint32_t));
    for (int j = 0; j < L; j++) {
        if (a[j] == 0) continue;
        uint64_t c = 0;
        for (int k = L - 1; k >= 0; k--) {
            uint64_t t = (uint64_t)a[j] * b[k] + fx_tmp[j + k] + c;
            fx_tmp[j + k] = (uint32_t)t; c = t >> 32;
        }
        int pos = j - 1;
        while (c && pos >= 0) {
            uint64_t t = (uint64_t)fx_tmp[pos] + c;
            fx_tmp[pos] = (uint32_t)t; c = t >> 32; pos--;
        }
    }
    memcpy(r, fx_tmp, (size_t)L * sizeof(uint32_t));
}
static void fx_recip(uint32_t *r, const uint32_t *b) {
    uint32_t *x = fx_new(), *t = fx_new(), *two = fx_new();
    uint64_t bt = ((uint64_t)b[0] << 32) | b[1];
    uint64_t q = UINT64_MAX / (bt + 1);
    x[0] = (uint32_t)(q >> 32); x[1] = (uint32_t)q;
    fx_set_int(two, 2);
    for (int it = 0; it < 12; it++) {
        fx_mul(t, b, x);
        fx_sub(t, two, t);
        fx_mul(x, x, t);
    }
    fx_copy(r, x);
    free(x); free(t); free(two);
}
static void fx_div(uint32_t *r, const uint32_t *a, const uint32_t *b) {
    uint32_t *t = fx_new();
    fx_recip(t, b);
    fx_mul(r, a, t);
    free(t);
}
static void fx_sqrt(uint32_t *r, const uint32_t *a) { /* a near 1 */
    uint32_t *y = fx_new(), *t = fx_new(), *three = fx_new();
    fx_set_int(y, 1); fx_set_int(three, 3);
    for (int it = 0; it < 16; it++) {
        fx_mul(t, y, y);
        fx_mul(t, a, t);
        fx_sub(t, three, t);
        fx_mul(y, y, t);
        fx_div_small(y, 2);
    }
    fx_mul(r, a, y);
    free(y); free(t); free(three);
}
static void fx_pow2neg(uint32_t *r, unsigned e) { /* r = 2^-e */
    fx_zero(r);
    unsigned j = (e + 31) / 32, sh = 32 * j - e;
    if (j == 0) { r[0] = 1; return; }
    if ((int)j >= fxL) return;
    r[j] = (uint32_t)1 << sh;
}

/* Borwein-accelerated alternating sum: sum_{k>=0} (-1)^k / base_k^s,
 * base_k = k+1 (eta) or 2k+1 (beta). */
static void altsum(uint32_t *res, unsigned s, int odd, int N) {
    int L = fxL;
    uint32_t *U = (uint32_t *)calloc((size_t)(N + 1) * (size_t)L, sizeof(uint32_t));
    uint32_t *T = fx_new(), *a = fx_new(), *term = fx_new();
    uint32_t *pos = fx_new(), *neg = fx_new(), *D = fx_new();
    int m;
    for (m = 0; m < N; m++)
        if (4ull * (uint64_t)(N + m) * (uint64_t)(N - m) <= (2ull * m + 1) * (2ull * m + 2)) break;
    fx_set_int(U + (size_t)m * L, 1);
    for (int i = m + 1; i <= N; i++) {
        uint32_t *u = U + (size_t)i * L;
        fx_copy(u, U + (size_t)(i - 1) * L);
        fx_mul_small(u, (uint32_t)(4ull * (uint64_t)(N + i - 1) * (uint64_t)(N - i + 1)));
        fx_div_small(u, (uint32_t)((2ull * i - 1) * (2ull * i)));
    }
    for (int i = m - 1; i >= 0; i--) {
        uint32_t *u = U + (size_t)i * L;
        fx_copy(u, U + (size_t)(i + 1) * L);
        fx_mul_small(u, (uint32_t)((2ull * i + 1) * (2ull * i + 2)));
        fx_div_small(u, (uint32_t)(4ull * (uint64_t)(N + i) * (uint64_t)(N - i)));
    }
    fx_zero(T);
    for (int k = N - 1; k >= 0; k--) {
        fx_add(T, T, U + (size_t)(k + 1) * L);
        uint32_t base = odd ? (uint32_t)(2 * k + 1) : (uint32_t)(k + 1);
        fx_set_int(a, 1);
        if (base > 1) {
            for (unsigned e = 0; e < s; e++) {
                fx_div_small(a, base);
                if (fx_iszero(a)) break;
            }
        }
        if (fx_iszero(a)) continue;
        fx_mul(term, T, a);
        if (k & 1) fx_add(neg, neg, term); else fx_add(pos, pos, term);
    }
    fx_add(D, T, U);
    fx_sub(term, pos, neg);
    fx_div(res, term, D);
    free(U); free(T); free(a); free(term); free(pos); free(neg); free(D);
}

/* R(s) = lambda(s)/beta(s), lambda(s) = eta(s)*(1-2^-s)/(1-2^(1-s)) */
static void compute_R(uint32_t *R, unsigned s, int N) {
    uint32_t *eta = fx_new(), *beta = fx_new(), *x = fx_new(), *y = fx_new(), *one = fx_new();
    altsum(eta, s, 0, N);
    altsum(beta, s, 1, N);
    fx_set_int(one, 1);
    fx_pow2neg(x, s);     fx_sub(x, one, x);
    fx_pow2neg(y, s - 1); fx_sub(y, one, y);
    fx_mul(eta, eta, x);
    fx_mul(beta, beta, y);
    fx_div(R, eta, beta);
    free(eta); free(beta); free(x); free(y); free(one);
}

static unsigned char *a334451_digs = NULL;
static idx_t a334451_nd = 0;

static void a334451_compute(idx_t Dd) {
    long bits = (long)(Dd * 3322 / 1000) + 64;
    fxL = (int)(bits / 32) + 2;
    if (fx_tmp) free(fx_tmp);
    fx_tmp = (uint32_t *)calloc((size_t)(2 * fxL), sizeof(uint32_t));
    int N = (int)(Dd * 1306 / 1000) + 10;

    uint32_t *B = fx_new(), *R = fx_new(), *t = fx_new(), *Q = fx_new();
    unsigned smax = 10;
    while ((uint64_t)smax * 477 <= (uint64_t)(Dd + 5) * 1000) smax *= 2;
    fx_set_int(B, 1);
    for (unsigned s = smax; s >= 10; s /= 2) {
        compute_R(R, s, N);
        fx_mul(t, R, B);
        fx_sqrt(B, t);
    }
    compute_R(R, 5, N);
    fx_div(t, R, B);
    fx_sqrt(Q, t);

    idx_t nd = Dd - 20;
    unsigned char *dg = (unsigned char *)malloc((size_t)nd);
    dg[0] = (unsigned char)Q[0];
    Q[0] = 0;
    for (idx_t i = 1; i < nd; i++) {
        fx_mul_small(Q, 10);
        dg[i] = (unsigned char)Q[0];
        Q[0] = 0;
    }
    if (a334451_digs) free(a334451_digs);
    a334451_digs = dg;
    a334451_nd = nd;
    free(B); free(R); free(t); free(Q);
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    if (n > a334451_nd) {
        idx_t Dd = n + 40;
        if (Dd < 160) Dd = 160;
        a334451_compute(Dd);
    }
    return (seq_t)a334451_digs[n - 1];
}
