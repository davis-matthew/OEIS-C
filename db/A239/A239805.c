/*
 * A239805  Decimal expansion of a constant related to A000620.
 * https://oeis.org/A239805
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = floor(10^(n+1) * c) mod 10, where c =
 *            rho*sqrt(F_x/(tau*Pi))/2 is the constant limit of
 *            A000620(n)/(A239803^n/n^(3/2)). Here T(x) = 1 + x*(T(x)^3 +
 *            2*T(x^3))/3, rho is its radius of convergence, tau = T(rho) =
 *            rho^(-1/2), F_x = (tau^3 + 2*T(rho^3))/3 + 2*rho^3*T'(rho^3).
 *            Computed by multip...
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 106 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

typedef uint32_t a239805_u32;
typedef uint64_t a239805_u64;

static int a239805_W = 0, a239805_L = 0;
static a239805_u32 *a239805_scr = 0;
static char *a239805_dig = 0;
static idx_t a239805_nd = 0;

static a239805_u32 *a239805_new(void) {
    return (a239805_u32 *)calloc((size_t)a239805_L, sizeof(a239805_u32));
}
static void a239805_zero(a239805_u32 *r) {
    for (int i = 0; i < a239805_L; i++) r[i] = 0;
}
static void a239805_setsmall(a239805_u32 *r, a239805_u32 v) {
    a239805_zero(r);
    r[a239805_W] = v;
}
static void a239805_copy(a239805_u32 *r, const a239805_u32 *a) {
    for (int i = 0; i < a239805_L; i++) r[i] = a[i];
}
static int a239805_cmp(const a239805_u32 *a, const a239805_u32 *b) {
    for (int i = a239805_L - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] > b[i] ? 1 : -1;
    }
    return 0;
}
static int a239805_iszero(const a239805_u32 *a) {
    for (int i = 0; i < a239805_L; i++) if (a[i]) return 0;
    return 1;
}
static int a239805_small(const a239805_u32 *a) {
    for (int i = 1; i < a239805_L; i++) if (a[i]) return 0;
    return a[0] < 256;
}
static void a239805_add(a239805_u32 *r, const a239805_u32 *a, const a239805_u32 *b) {
    a239805_u64 c = 0;
    for (int i = 0; i < a239805_L; i++) {
        c += (a239805_u64)a[i] + b[i];
        r[i] = (a239805_u32)c;
        c >>= 32;
    }
}
static void a239805_sub(a239805_u32 *r, const a239805_u32 *a, const a239805_u32 *b) {
    a239805_u64 br = 0;
    for (int i = 0; i < a239805_L; i++) {
        a239805_u64 d = (a239805_u64)a[i] - (a239805_u64)b[i] - br;
        r[i] = (a239805_u32)d;
        br = (d >> 63) & 1;
    }
}
static void a239805_mulsmall(a239805_u32 *r, const a239805_u32 *a, a239805_u32 m) {
    a239805_u64 c = 0;
    for (int i = 0; i < a239805_L; i++) {
        a239805_u64 t = (a239805_u64)a[i] * m + c;
        r[i] = (a239805_u32)t;
        c = t >> 32;
    }
}
static void a239805_divsmall(a239805_u32 *r, const a239805_u32 *a, a239805_u32 d) {
    a239805_u64 rem = 0;
    for (int i = a239805_L - 1; i >= 0; i--) {
        a239805_u64 cur = (rem << 32) | a[i];
        r[i] = (a239805_u32)(cur / d);
        rem = cur % d;
    }
}
static void a239805_mul(a239805_u32 *r, const a239805_u32 *a, const a239805_u32 *b) {
    int L = a239805_L, W = a239805_W;
    a239805_u32 *s = a239805_scr;
    for (int i = 0; i < 2 * L; i++) s[i] = 0;
    for (int i = 0; i < L; i++) {
        a239805_u64 carry = 0;
        if (a[i] == 0) continue;
        for (int j = 0; j < L; j++) {
            a239805_u64 t = (a239805_u64)a[i] * b[j] + s[i + j] + carry;
            s[i + j] = (a239805_u32)t;
            carry = t >> 32;
        }
        s[i + L] = (a239805_u32)carry;
    }
    for (int k = 0; k < L; k++) r[k] = s[k + W];
}
static void a239805_recip(a239805_u32 *r, const a239805_u32 *b) {
    int W = a239805_W;
    a239805_u32 *e = a239805_new(), *t = a239805_new(), *two = a239805_new();
    a239805_setsmall(two, 2);
    a239805_u64 bh = ((a239805_u64)b[W] << 32) | b[W - 1];
    a239805_u64 q = ~(a239805_u64)0 / bh;
    a239805_zero(r);
    r[W - 1] = (a239805_u32)q;
    r[W] = (a239805_u32)(q >> 32);
    long bits = 24;
    while (bits < 32L * W + 64) {
        a239805_mul(e, b, r);
        a239805_sub(t, two, e);
        a239805_mul(r, r, t);
        bits *= 2;
    }
    free(e); free(t); free(two);
}
static void a239805_div(a239805_u32 *r, const a239805_u32 *a, const a239805_u32 *b) {
    a239805_u32 *inv = a239805_new();
    a239805_recip(inv, b);
    a239805_mul(r, a, inv);
    free(inv);
}

/* T(x) and T'(x) for T = 1 + x(T^3 + 2T(x^3))/3, small x */
static void a239805_evalT(const a239805_u32 *x, a239805_u32 *T, a239805_u32 *Tp) {
    int W = a239805_W;
    a239805_u32 *y = a239805_new(), *S = a239805_new(), *Sp = a239805_new();
    a239805_u32 *one = a239805_new(), *T2 = a239805_new(), *T3 = a239805_new();
    a239805_u32 *s = a239805_new(), *m = a239805_new(), *rhs = a239805_new();
    a239805_u32 *d = a239805_new(), *q = a239805_new(), *den = a239805_new(), *dd = a239805_new();
    (void)W;
    a239805_setsmall(one, 1);
    a239805_mul(y, x, x);
    a239805_mul(y, y, x);
    if (a239805_iszero(y)) {
        a239805_setsmall(S, 1);
        a239805_setsmall(Sp, 1);
    } else {
        a239805_evalT(y, S, Sp);
    }
    a239805_setsmall(T, 1);
    for (int it = 0; it < 400; it++) {
        a239805_mul(T2, T, T);
        a239805_mul(T3, T2, T);
        a239805_add(s, T3, S);
        a239805_add(s, s, S);
        a239805_divsmall(s, s, 3);
        a239805_mul(m, x, s);
        a239805_add(rhs, one, m);
        if (a239805_cmp(rhs, T) <= 0) break;
        a239805_sub(d, rhs, T);
        a239805_mul(q, x, T2);
        a239805_sub(den, one, q);
        a239805_div(dd, d, den);
        a239805_add(T, T, dd);
        if (a239805_small(d)) break;
    }
    a239805_mul(T2, T, T);
    a239805_mul(T3, T2, T);
    a239805_add(s, T3, S);
    a239805_add(s, s, S);
    a239805_divsmall(s, s, 3);
    a239805_mul(m, y, Sp);
    a239805_mulsmall(m, m, 2);
    a239805_add(s, s, m);
    a239805_mul(q, x, T2);
    a239805_sub(den, one, q);
    a239805_div(Tp, s, den);
    free(y); free(S); free(Sp); free(one); free(T2); free(T3);
    free(s); free(m); free(rhs); free(d); free(q); free(den); free(dd);
}

static void a239805_atan_inv(a239805_u32 *r, a239805_u32 k) {
    a239805_u32 *cur = a239805_new(), *pos = a239805_new(), *neg = a239805_new(), *t = a239805_new();
    a239805_u32 k2 = k * k;
    a239805_setsmall(cur, 1);
    a239805_divsmall(cur, cur, k);
    for (a239805_u32 j = 0;; j++) {
        if (a239805_iszero(cur)) break;
        a239805_divsmall(t, cur, 2 * j + 1);
        if ((j & 1) == 0) a239805_add(pos, pos, t);
        else a239805_add(neg, neg, t);
        a239805_divsmall(cur, cur, k2);
    }
    a239805_sub(r, pos, neg);
    free(cur); free(pos); free(neg); free(t);
}

static void a239805_compute(idx_t n) {
    idx_t Dt = (n + 1) * 5 / 4 + 40;
    int W = (int)(Dt * 10 / 96) + 5;
    a239805_W = W;
    a239805_L = W + 1;
    int L = a239805_L;
    a239805_scr = (a239805_u32 *)calloc((size_t)(2 * L + 2), sizeof(a239805_u32));

    a239805_u32 *tau = a239805_new(), *v = a239805_new(), *v2 = a239805_new(), *v3 = a239805_new();
    a239805_u32 *x = a239805_new(), *T = a239805_new(), *Tp = a239805_new(), *h = a239805_new();
    a239805_u32 *p1 = a239805_new(), *pp = a239805_new(), *v9 = a239805_new(), *t1 = a239805_new();
    a239805_u32 *t2 = a239805_new(), *Dd = a239805_new(), *one = a239805_new(), *step = a239805_new();
    a239805_u32 *diff = a239805_new();
    a239805_setsmall(one, 1);
    a239805_setsmall(h, 1);
    h[W - 1] = 0x80000000u;
    a239805_setsmall(tau, 1);
    tau[W - 1] = 3506840797u;

    for (int it = 0; it < 200; it++) {
        a239805_recip(v, tau);
        a239805_mul(v2, v, v);
        a239805_mul(v3, v2, v);
        a239805_mul(x, v3, v3);
        a239805_evalT(x, T, Tp);
        a239805_mul(p1, v2, T);
        a239805_add(pp, h, p1);
        a239805_mul(v9, x, v3);
        a239805_mul(t1, v3, T);
        a239805_mulsmall(t1, t1, 2);
        a239805_mul(t2, v9, Tp);
        a239805_mulsmall(t2, t2, 6);
        a239805_add(Dd, one, t1);
        a239805_add(Dd, Dd, t2);
        if (a239805_cmp(pp, tau) >= 0) {
            a239805_sub(diff, pp, tau);
            a239805_div(step, diff, Dd);
            a239805_add(tau, tau, step);
        } else {
            a239805_sub(diff, tau, pp);
            a239805_div(step, diff, Dd);
            a239805_sub(tau, tau, step);
        }
        if (a239805_small(step)) break;
    }

    /* F_x = (tau^3 + 2T)/3 + 2 x T' with x = rho^3 */
    a239805_u32 *tau3 = a239805_new(), *Fx = a239805_new(), *pi = a239805_new();
    a239805_u32 *a5 = a239805_new(), *a239 = a239805_new(), *tp = a239805_new(), *Q = a239805_new();
    a239805_mul(tau3, tau, tau);
    a239805_mul(tau3, tau3, tau);
    a239805_add(Fx, tau3, T);
    a239805_add(Fx, Fx, T);
    a239805_divsmall(Fx, Fx, 3);
    a239805_mul(t1, x, Tp);
    a239805_mulsmall(t1, t1, 2);
    a239805_add(Fx, Fx, t1);

    a239805_atan_inv(a5, 5);
    a239805_atan_inv(a239, 239);
    a239805_mulsmall(a5, a5, 16);
    a239805_mulsmall(a239, a239, 4);
    a239805_sub(pi, a5, a239);

    a239805_mul(tp, tau, pi);
    a239805_div(Q, Fx, tp);

    /* y = 1/sqrt(Q) by Newton */
    a239805_u32 *y = a239805_new(), *y2 = a239805_new(), *w = a239805_new(), *three = a239805_new();
    a239805_u32 *yn = a239805_new();
    a239805_setsmall(three, 3);
    a239805_setsmall(y, 1);
    y[W - 1] = 0x66666666u;
    for (int it = 0; it < 200; it++) {
        a239805_mul(y2, y, y);
        a239805_mul(w, Q, y2);
        a239805_sub(w, three, w);
        a239805_mul(yn, y, w);
        a239805_divsmall(yn, yn, 2);
        if (a239805_cmp(yn, y) >= 0) a239805_sub(diff, yn, y);
        else a239805_sub(diff, y, yn);
        a239805_copy(y, yn);
        if (a239805_small(diff)) break;
    }
    a239805_u32 *c = a239805_new();
    a239805_mul(c, Q, y);      /* sqrt(Q) */
    a239805_mul(c, c, v2);     /* times rho */
    a239805_divsmall(c, c, 2);

    idx_t chunks = (Dt + 8) / 9;
    if (a239805_dig) free(a239805_dig);
    a239805_dig = (char *)malloc((size_t)(chunks * 9 + 1));
    for (idx_t ch = 0; ch < chunks; ch++) {
        a239805_u64 carry = 0;
        for (int i = 0; i < W; i++) {
            a239805_u64 t = (a239805_u64)c[i] * 1000000000ULL + carry;
            c[i] = (a239805_u32)t;
            carry = t >> 32;
        }
        a239805_u32 cv = (a239805_u32)carry;
        for (int k = 8; k >= 0; k--) {
            a239805_dig[ch * 9 + (idx_t)k] = (char)('0' + (cv % 10));
            cv /= 10;
        }
    }
    a239805_nd = Dt;

    free(tau); free(v); free(v2); free(v3); free(x); free(T); free(Tp); free(h);
    free(p1); free(pp); free(v9); free(t1); free(t2); free(Dd); free(one); free(step);
    free(diff); free(tau3); free(Fx); free(pi); free(a5); free(a239); free(tp); free(Q);
    free(y); free(y2); free(w); free(three); free(yn); free(c);
    free(a239805_scr);
    a239805_scr = 0;
}

seq_t a(idx_t n) {
    if (a239805_dig == 0 || n >= a239805_nd) a239805_compute(n);
    return (seq_t)(a239805_dig[n] - '0');
}
