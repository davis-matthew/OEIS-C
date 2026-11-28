/*
 * A239808  Decimal expansion of a constant related to A000623.
 * https://oeis.org/A239808
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   with s(x) = 1 + x*(s(x)^3 + 2*s(x^3))/3 (radius rho, s(rho)=tau,
 *            rho*tau^2=1), A000623(n) ~ C * A239803^n / n^(3/2), where
 *            A239803 = 1/rho and C = K*(1 + rho - 2*tau*rho), K =
 *            c1/(2*sqrt(Pi)), c1^2 = (tau^3 + 2*s(rho^3) +
 *            6*rho^3*s'(rho^3))/(3*tau). a(n) = n+1-th digit after the
 *            decimal point of...
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 106 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

typedef uint32_t nb_u32;
typedef uint64_t nb_u64;

static int nb_NL, nb_FL;
static nb_u32 *nb_scr = 0;

static nb_u32 *nb_new(void) { return (nb_u32 *)calloc((size_t)nb_NL, sizeof(nb_u32)); }
static void nb_setup(int F) {
    nb_FL = F; nb_NL = F + 2;
    if (nb_scr) free(nb_scr);
    nb_scr = (nb_u32 *)malloc(sizeof(nb_u32) * (size_t)(2 * nb_NL));
}
static void nb_copy(nb_u32 *r, const nb_u32 *a) { for (int i = 0; i < nb_NL; i++) r[i] = a[i]; }
static void nb_set_u(nb_u32 *r, nb_u32 v) { for (int i = 0; i < nb_NL; i++) r[i] = 0; r[nb_FL] = v; }
static int nb_is_zero(const nb_u32 *a) { for (int i = 0; i < nb_NL; i++) if (a[i]) return 0; return 1; }
static int nb_tiny(const nb_u32 *a) { for (int i = 2; i < nb_NL; i++) if (a[i]) return 0; return 1; }
static int nb_cmp(const nb_u32 *a, const nb_u32 *b) {
    for (int i = nb_NL - 1; i >= 0; i--) {
        if (a[i] > b[i]) return 1;
        if (a[i] < b[i]) return -1;
    }
    return 0;
}
static void nb_add(nb_u32 *r, const nb_u32 *a, const nb_u32 *b) {
    nb_u64 c = 0;
    for (int i = 0; i < nb_NL; i++) { c += (nb_u64)a[i] + b[i]; r[i] = (nb_u32)c; c >>= 32; }
}
static void nb_sub(nb_u32 *r, const nb_u32 *a, const nb_u32 *b) {
    nb_u64 br = 0;
    for (int i = 0; i < nb_NL; i++) {
        nb_u64 d = (nb_u64)a[i] - b[i] - br;
        r[i] = (nb_u32)d; br = (d >> 63) & 1;
    }
}
static void nb_mul(nb_u32 *r, const nb_u32 *a, const nb_u32 *b) {
    int i, j; nb_u32 *p = nb_scr;
    for (i = 0; i < 2 * nb_NL; i++) p[i] = 0;
    for (i = 0; i < nb_NL; i++) {
        nb_u64 c = 0, ai = a[i];
        if (!ai) continue;
        for (j = 0; j < nb_NL; j++) { c += (nb_u64)p[i + j] + ai * b[j]; p[i + j] = (nb_u32)c; c >>= 32; }
        p[i + nb_NL] = (nb_u32)c;
    }
    for (i = 0; i < nb_NL; i++) r[i] = p[i + nb_FL];
}
static void nb_mul_u(nb_u32 *r, const nb_u32 *a, nb_u32 m) {
    nb_u64 c = 0;
    for (int i = 0; i < nb_NL; i++) { c += (nb_u64)a[i] * m; r[i] = (nb_u32)c; c >>= 32; }
}
static void nb_div_u(nb_u32 *r, const nb_u32 *a, nb_u32 m) {
    nb_u64 rem = 0;
    for (int i = nb_NL - 1; i >= 0; i--) {
        nb_u64 cur = (rem << 32) | a[i];
        r[i] = (nb_u32)(cur / m); rem = cur % m;
    }
}
static double nb_to_double(const nb_u32 *a) {
    double d = 0;
    for (int i = nb_NL - 1; i >= 0 && i >= nb_NL - 4; i--) d = d * 4294967296.0 + (double)a[i];
    return d * 5.421010862427522e-20;
}
static void nb_from_double(nb_u32 *r, double d) {
    for (int i = 0; i < nb_NL; i++) r[i] = 0;
    nb_u32 ip = (nb_u32)d;
    r[nb_FL] = ip;
    double f = (d - (double)ip) * 4294967296.0;
    nb_u32 l = (nb_u32)f; r[nb_FL - 1] = l;
    f = (f - (double)l) * 4294967296.0;
    r[nb_FL - 2] = (nb_u32)f;
}
static void nb_recip(nb_u32 *r, const nb_u32 *x) {
    double xd = nb_to_double(x);
    nb_u32 *t = nb_new(), *u = nb_new(), *two = nb_new();
    nb_from_double(r, 1.0 / xd);
    nb_set_u(two, 2);
    int bits = 40;
    for (;;) {
        nb_mul(t, x, r); nb_sub(u, two, t); nb_mul(r, r, u);
        if (bits >= 32 * nb_FL + 64) break;
        bits *= 2;
    }
    free(t); free(u); free(two);
}
static void nb_sqrt(nb_u32 *r, const nb_u32 *x) {
    double xd = nb_to_double(x), sq = 1.0;
    for (int i = 0; i < 80; i++) sq = 0.5 * (sq + xd / sq);
    nb_u32 *q = nb_new(), *t = nb_new(), *u = nb_new(), *three = nb_new();
    nb_from_double(q, 1.0 / sq);
    nb_set_u(three, 3);
    int bits = 40;
    for (;;) {
        nb_mul(t, q, q); nb_mul(t, t, x); nb_sub(u, three, t);
        nb_mul(q, q, u); nb_div_u(q, q, 2);
        if (bits >= 32 * nb_FL + 64) break;
        bits *= 2;
    }
    nb_mul(r, x, q);
    free(q); free(t); free(u); free(three);
}
/* pi by Machin's formula: 16 atan(1/5) - 4 atan(1/239) */
static void nb_pi(nb_u32 *r) {
    nb_u32 *pos = nb_new(), *neg = nb_new(), *p = nb_new(), *q = nb_new();
    for (int w = 0; w < 2; w++) {
        nb_u32 m = w == 0 ? 5 : 239, wt = w == 0 ? 16 : 4;
        nb_set_u(p, wt); nb_div_u(p, p, m);
        for (nb_u32 k = 0; !nb_is_zero(p); k++) {
            nb_div_u(q, p, 2 * k + 1);
            int toPos = (w == 0) ? (k % 2 == 0) : (k % 2 == 1);
            if (toPos) nb_add(pos, pos, q); else nb_add(neg, neg, q);
            nb_div_u(p, p, m * m);
        }
    }
    nb_sub(r, pos, neg);
    free(pos); free(neg); free(p); free(q);
}

/* evaluate S = s(y), Sp = s'(y) for s(y) = 1 + y (s^3 + 2 s(y^3))/3 */
static void nb_s_eval(const nb_u32 *y, nb_u32 *S, nb_u32 *Sp) {
    nb_u32 *y2 = nb_new(), *y3 = nb_new(), *g = nb_new(), *gp = nb_new(), *tg2 = nb_new();
    nb_u32 *one = nb_new(), *two = nb_new(), *s = nb_new(), *r = nb_new(), *s2 = nb_new();
    nb_u32 *s3 = nb_new(), *q = nb_new(), *A = nb_new(), *G = nb_new(), *d = nb_new();
    nb_u32 *t = nb_new(), *u = nb_new(), *Gp = nb_new();
    int it, sign;
    nb_mul(y2, y, y); nb_mul(y3, y2, y);
    if (nb_is_zero(y3)) { nb_set_u(g, 1); nb_set_u(gp, 1); }
    else nb_s_eval(y3, g, gp);
    nb_set_u(one, 1); nb_set_u(two, 2);
    nb_add(tg2, g, g);
    nb_add(t, tg2, one); nb_mul(t, t, y); nb_div_u(t, t, 3); nb_add(s, one, t);
    nb_copy(r, one);
    for (it = 0; it < 200; it++) {
        nb_mul(s2, s, s); nb_mul(s3, s2, s);
        nb_add(q, s3, tg2); nb_mul(q, q, y); nb_div_u(q, q, 3);
        if (nb_cmp(s, one) >= 0) nb_sub(A, s, one); else for (int i = 0; i < nb_NL; i++) A[i] = 0;
        if (nb_cmp(A, q) >= 0) { nb_sub(G, A, q); sign = 1; } else { nb_sub(G, q, A); sign = 0; }
        nb_mul(d, G, r);
        if (sign) nb_sub(s, s, d); else nb_add(s, s, d);
        nb_mul(t, y, s2); nb_sub(Gp, one, t);
        nb_mul(t, Gp, r); nb_sub(u, two, t); nb_mul(r, r, u);
        if (nb_tiny(d)) break;
    }
    nb_mul(s2, s, s); nb_mul(s3, s2, s);
    nb_mul(t, y, s2); nb_sub(Gp, one, t);
    for (it = 0; it < 2; it++) {
        nb_mul(t, Gp, r); nb_sub(u, two, t); nb_mul(r, r, u);
    }
    nb_add(q, s3, tg2); nb_div_u(q, q, 3);
    nb_mul(t, y3, gp); nb_add(t, t, t);
    nb_add(q, q, t);
    nb_mul(Sp, q, r);
    nb_copy(S, s);
    free(y2); free(y3); free(g); free(gp); free(tg2); free(one); free(two); free(s); free(r);
    free(s2); free(s3); free(q); free(A); free(G); free(d); free(t); free(u); free(Gp);
}

static char *c239808_digs = 0;
static long long c239808_nd = 0;

static void c239808_compute(long long D) {
    nb_setup((int)(D / 9 + 6));
    nb_u32 *tau = nb_new(), *iT = nb_new(), *i2 = nb_new(), *y = nb_new(), *S = nb_new(), *Sp = nb_new();
    nb_u32 *tau2 = nb_new(), *t = nb_new(), *P = nb_new(), *h = nb_new(), *hp = nb_new();
    nb_u32 *rh = nb_new(), *d = nb_new(), *one = nb_new(), *th = nb_new(), *a = nb_new(), *b = nb_new();
    nb_u32 *pi = nb_new(), *K2 = nb_new(), *K = nb_new(), *f = nb_new(), *C = nb_new();
    int it, sign;
    nb_set_u(one, 1);
    nb_set_u(th, 3); nb_div_u(th, th, 2);
    nb_set_u(tau, 1813); nb_div_u(tau, tau, 1000);
    for (it = 0; it < 200; it++) {
        nb_recip(iT, tau); nb_mul(i2, iT, iT); nb_mul(y, i2, i2); nb_mul(y, y, i2);
        nb_s_eval(y, S, Sp);
        nb_mul(tau2, tau, tau); nb_sub(t, tau, th); nb_mul(P, tau2, t);
        if (nb_cmp(P, S) >= 0) { nb_sub(h, P, S); sign = 1; } else { nb_sub(h, S, P); sign = 0; }
        nb_sub(t, tau, one); nb_mul(a, tau, t); nb_mul_u(a, a, 3);
        nb_mul(b, y, Sp); nb_mul(b, b, iT); nb_mul_u(b, b, 6);
        nb_add(hp, a, b);
        nb_recip(rh, hp); nb_mul(d, h, rh);
        if (sign) nb_sub(tau, tau, d); else nb_add(tau, tau, d);
        if (nb_tiny(d)) break;
    }
    nb_recip(iT, tau); nb_mul(i2, iT, iT); nb_mul(y, i2, i2); nb_mul(y, y, i2);
    nb_s_eval(y, S, Sp);
    nb_mul(tau2, tau, tau); nb_mul(P, tau2, tau);      /* tau^3 */
    nb_add(P, P, S); nb_add(P, P, S);
    nb_mul(b, y, Sp); nb_mul_u(b, b, 6); nb_add(P, P, b);
    nb_mul(P, P, iT); nb_div_u(P, P, 3);               /* c1^2 */
    nb_pi(pi); nb_mul_u(pi, pi, 4); nb_recip(rh, pi);
    nb_mul(K2, P, rh); nb_sqrt(K, K2);
    nb_add(f, one, i2); nb_add(t, iT, iT); nb_sub(f, f, t);
    nb_mul(C, K, f);
    if (c239808_digs) free(c239808_digs);
    c239808_digs = (char *)malloc((size_t)D);
    C[nb_FL] = 0; C[nb_FL + 1] = 0;
    for (long long k = 0; k < D; k++) {
        nb_mul_u(C, C, 10);
        c239808_digs[k] = (char)C[nb_FL];
        C[nb_FL] = 0; C[nb_FL + 1] = 0;
    }
    c239808_nd = D;
    free(tau); free(iT); free(i2); free(y); free(S); free(Sp); free(tau2); free(t); free(P);
    free(h); free(hp); free(rh); free(d); free(one); free(th); free(a); free(b); free(pi);
    free(K2); free(K); free(f); free(C);
}

seq_t a(idx_t n)
{
    if ((long long)n >= c239808_nd) {
        long long D = 2 * ((long long)n + 1);
        if (D < 64) D = 64;
        c239808_compute(D);
    }
    return (seq_t)(unsigned)c239808_digs[n];
}
