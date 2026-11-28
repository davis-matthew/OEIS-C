/*
 * A261340  Decimal expansion of the radius of convergence of the generating
 *          function of A000598, the number of rooted ternary trees of n
 *          vertices.
 * https://oeis.org/A261340
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   rho = radius of convergence of A(x) = Sum_{n>=0} A000598(n) x^n,
 *            where A(x) = 1 + x*(A(x)^3 + 3*A(x)*A(x^2) + 2*A(x^3))/6. rho is
 *            the root of h(x) = F(x,y) with y = sqrt(2/x - A(x^2)), where
 *            F(x,y) = 1 + x*(y^3+3*y*A(x^2)+2*A(x^3))/6 - y and dF/dy = 0
 *            (square-root singularity). a(n) = n-th decima...
 * Range:     u8 n <= 96, u16 n <= 96, u32 n <= 96, u64 n <= 96, u128 n <= 96,
 *            big any n
 * Validated: partial, pass, 97 terms through n = 96 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

#define BMAX 256
typedef struct { uint32_t d[BMAX]; } rho_big;

static int rho_nl, rho_f;
static rho_big rho_X;
static rho_big rho_cv[256];
static int rho_ce[256];
static int rho_cn;
static char *rho_dig = NULL;
static int rho_ndig = 0;

static void rb_zero(rho_big *a) { for (int i = 0; i < rho_nl; i++) a->d[i] = 0; }
static void rb_copy(rho_big *r, const rho_big *a) { for (int i = 0; i < rho_nl; i++) r->d[i] = a->d[i]; }
static void rb_set_u(rho_big *a, uint32_t u) { rb_zero(a); a->d[rho_f] = u; }
static int rb_isneg(const rho_big *a) { return (int)((a->d[rho_nl - 1] >> 31) & 1); }
static void rb_negate(rho_big *a) {
    uint64_t c = 1;
    for (int i = 0; i < rho_nl; i++) { c += (uint32_t)~a->d[i]; a->d[i] = (uint32_t)c; c >>= 32; }
}
static void rb_add(rho_big *r, const rho_big *a, const rho_big *b) {
    uint64_t c = 0;
    for (int i = 0; i < rho_nl; i++) { c += (uint64_t)a->d[i] + b->d[i]; r->d[i] = (uint32_t)c; c >>= 32; }
}
static void rb_sub(rho_big *r, const rho_big *a, const rho_big *b) {
    uint64_t br = 0;
    for (int i = 0; i < rho_nl; i++) {
        uint64_t v = (uint64_t)a->d[i] - b->d[i] - br;
        r->d[i] = (uint32_t)v;
        br = (v >> 63) & 1;
    }
}
static void rb_mul(rho_big *r, const rho_big *a, const rho_big *b) {
    static uint32_t p[2 * BMAX];
    rho_big x, y;
    int sg = 0, nl = rho_nl;
    rb_copy(&x, a); rb_copy(&y, b);
    if (rb_isneg(&x)) { rb_negate(&x); sg ^= 1; }
    if (rb_isneg(&y)) { rb_negate(&y); sg ^= 1; }
    for (int i = 0; i < 2 * nl; i++) p[i] = 0;
    for (int i = 0; i < nl; i++) {
        if (!x.d[i]) continue;
        uint64_t c = 0;
        for (int j = 0; j < nl; j++) {
            c += (uint64_t)x.d[i] * y.d[j] + p[i + j];
            p[i + j] = (uint32_t)c;
            c >>= 32;
        }
        p[i + nl] = (uint32_t)c;
    }
    for (int k = 0; k < nl; k++) r->d[k] = p[rho_f + k];
    if (sg) rb_negate(r);
}
static void rb_mul_u(rho_big *a, uint32_t u) {
    uint64_t c = 0;
    for (int i = 0; i < rho_nl; i++) { c += (uint64_t)a->d[i] * u; a->d[i] = (uint32_t)c; c >>= 32; }
}
static void rb_div_u(rho_big *a, uint32_t u) {
    int sg = rb_isneg(a);
    if (sg) rb_negate(a);
    uint64_t rem = 0;
    for (int i = rho_nl - 1; i >= 0; i--) {
        rem = (rem << 32) | a->d[i];
        a->d[i] = (uint32_t)(rem / u);
        rem %= u;
    }
    if (sg) rb_negate(a);
}
/* |a| < 2^(32*(k - f)) i.e. all limbs with index >= k are zero */
static int rb_below(const rho_big *a, int k) {
    rho_big t;
    rb_copy(&t, a);
    if (rb_isneg(&t)) rb_negate(&t);
    for (int i = k; i < rho_nl; i++) if (t.d[i]) return 0;
    return 1;
}
static double rb_mant(const rho_big *a, int *ex, int *sg) {
    rho_big t;
    rb_copy(&t, a);
    *sg = rb_isneg(&t);
    if (*sg) rb_negate(&t);
    int k = rho_nl - 1;
    while (k >= 0 && t.d[k] == 0) k--;
    if (k < 0) { *ex = 0; return 0.0; }
    double m = 0.0;
    for (int j = 0; j < 3; j++) {
        uint32_t l = (k - j >= 0) ? t.d[k - j] : 0u;
        m = m * 4294967296.0 + (double)l;
    }
    *ex = 32 * (k - 2 - rho_f);
    return m;
}
static void rb_from_double(rho_big *r, double d) {
    int sg = 0;
    if (d < 0) { sg = 1; d = -d; }
    rb_zero(r);
    uint32_t ip = (uint32_t)d;
    double fr = d - (double)ip;
    r->d[rho_f] = ip;
    for (int i = 1; i <= 2; i++) {
        fr *= 4294967296.0;
        uint32_t l = (uint32_t)fr;
        fr -= (double)l;
        r->d[rho_f - i] = l;
    }
    if (sg) rb_negate(r);
}
static void rb_pow(rho_big *r, const rho_big *x, int e) {
    rho_big base;
    rb_copy(&base, x);
    rb_set_u(r, 1);
    while (e) {
        if (e & 1) rb_mul(r, r, &base);
        e >>= 1;
        if (e) rb_mul(&base, &base, &base);
    }
}

/* index in cache of A(X^e) */
static int rho_get(int e) {
    for (int i = 0; i < rho_cn; i++) if (rho_ce[i] == e) return i;
    rho_big t, one, y, y2, y3, yb, s, d, ny;
    rb_pow(&t, &rho_X, e);
    rb_set_u(&one, 1);
    int small = 1;
    for (int i = rho_f / 2; i < rho_nl; i++) if (t.d[i]) { small = 0; break; }
    rb_add(&y, &one, &t);
    if (!small) {
        int bi = rho_get(2 * e);
        int ci = rho_get(3 * e);
        const rho_big *pb = &rho_cv[bi];
        const rho_big *pc = &rho_cv[ci];
        for (int it = 0; it < 3000; it++) {
            rb_mul(&y2, &y, &y);
            rb_mul(&y3, &y2, &y);
            rb_mul(&yb, &y, pb);
            rb_mul_u(&yb, 3);
            rb_add(&s, &y3, &yb);
            rb_copy(&d, pc);
            rb_mul_u(&d, 2);
            rb_add(&s, &s, &d);
            rb_mul(&s, &s, &t);
            rb_div_u(&s, 6);
            rb_add(&ny, &one, &s);
            rb_sub(&d, &ny, &y);
            rb_copy(&y, &ny);
            if (rb_below(&d, 1)) break;
        }
    }
    int idx = rho_cn++;
    rho_ce[idx] = e;
    rb_copy(&rho_cv[idx], &y);
    return idx;
}

static void rho_h(rho_big *h, const rho_big *x) {
    rho_big r, tmp, two, s, ir, q, y, y2, y3, yb, sum, d, three;
    rb_copy(&rho_X, x);
    rho_cn = 0;
    int ib = rho_get(2);
    int ic = rho_get(3);
    const rho_big *B = &rho_cv[ib];
    const rho_big *C = &rho_cv[ic];
    rb_set_u(&two, 2);
    rb_set_u(&three, 3);
    /* r = 1/x */
    rb_set_u(&r, 28);
    rb_div_u(&r, 10);
    for (int i = 0; i < 14; i++) {
        rb_mul(&tmp, x, &r);
        rb_sub(&tmp, &two, &tmp);
        rb_mul(&r, &r, &tmp);
    }
    rb_mul_u(&r, 2);
    rb_sub(&s, &r, B);              /* s = 2/x - A(x^2) */
    rb_set_u(&ir, 1);
    rb_div_u(&ir, 2);
    for (int i = 0; i < 16; i++) {  /* ir -> 1/sqrt(s) */
        rb_mul(&q, &ir, &ir);
        rb_mul(&q, &q, &s);
        rb_sub(&q, &three, &q);
        rb_mul(&ir, &ir, &q);
        rb_div_u(&ir, 2);
    }
    rb_mul(&y, &s, &ir);
    rb_mul(&y2, &y, &y);
    rb_mul(&y3, &y2, &y);
    rb_mul(&yb, &y, B);
    rb_mul_u(&yb, 3);
    rb_add(&sum, &y3, &yb);
    rb_copy(&d, C);
    rb_mul_u(&d, 2);
    rb_add(&sum, &sum, &d);
    rb_mul(&sum, &sum, x);
    rb_div_u(&sum, 6);
    rb_set_u(&tmp, 1);
    rb_add(&sum, &sum, &tmp);
    rb_sub(h, &sum, &y);
}

static void rho_compute(int D) {
    rho_f = (D * 10) / 96 + 5;
    rho_nl = rho_f + 2;
    rho_big x0, x1, h0, h1, dx, dh, iv, st, xn;
    rb_set_u(&x0, 355); rb_div_u(&x0, 1000);
    rb_set_u(&x1, 356); rb_div_u(&x1, 1000);
    rho_h(&h0, &x0);
    rho_h(&h1, &x1);
    for (int it = 0; it < 80; it++) {
        rb_sub(&dx, &x1, &x0);
        if (rb_below(&dx, 2)) break;
        rb_sub(&dh, &h1, &h0);
        int ex, eh, sx, sh;
        double mx = rb_mant(&dx, &ex, &sx);
        double mh = rb_mant(&dh, &eh, &sh);
        if (mh == 0.0) break;
        double inv = mx / mh;
        int shift = ex - eh;
        while (shift > 0) { inv *= 2.0; shift--; }
        while (shift < 0) { inv *= 0.5; shift++; }
        if (sx != sh) inv = -inv;
        rb_from_double(&iv, inv);
        rb_mul(&st, &h1, &iv);
        rb_sub(&xn, &x1, &st);
        rb_copy(&x0, &x1);
        rb_copy(&h0, &h1);
        rb_copy(&x1, &xn);
        rho_h(&h1, &x1);
    }
    if (rho_dig) free(rho_dig);
    rho_dig = (char *)malloc((size_t)D);
    rho_big f;
    rb_copy(&f, &x1);
    f.d[rho_f] = 0;
    for (int i = 0; i < D; i++) {
        rb_mul_u(&f, 10);
        rho_dig[i] = (char)f.d[rho_f];
        f.d[rho_f] = 0;
    }
    rho_ndig = D;
}

seq_t a(idx_t n) {
    if (n >= (idx_t)rho_ndig) {
        int D = 120;
        if (2 * rho_ndig > D) D = 2 * rho_ndig;
        if ((long long)n + 10 > D) D = (int)n + 10;
        if (D > 2300) D = 2300;
        rho_compute(D);
    }
    return (seq_t)rho_dig[n];
}
