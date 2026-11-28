/*
 * A077467  Sum of binary digits of A077465(n).
 * https://oeis.org/A077467
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A000120(A077465(n)). A077465(1)=1, A077465(2)=3,
 *            A077465(n+1) = 2*A077465(n)+s, s = +1 or -1, whichever gives the
 *            smaller A006046(m)/m^theta, theta = log(3)/log(2). Every term is
 *            odd, so wt(2x+1) = wt(x)+1 and wt(2x-1) = wt(x). That gives
 *            a(1)=1, a(2)=2, a(n+1) = a(n) + [s = +1]. A006046 v...
 * Range:     u8 n <= 74, u16 n <= 74, u32 n <= 74, u64 n <= 74, u128 n <= 74,
 *            big any n
 * Validated: partial, pass, 74 terms through n = 74 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <math.h>

#define P_BL 400

typedef struct { uint32_t d[P_BL]; } P_big;

static P_big P_lo, P_mid, P_hi, P_m;
static uint32_t *P_pop = NULL;
static size_t P_cnt = 0, P_cap = 0;

static void P_bset(P_big *x, uint32_t v) {
    int i;
    for (i = 0; i < P_BL; i++) x->d[i] = 0;
    x->d[0] = v;
}

static void P_badd(P_big *r, const P_big *x, const P_big *y) {
    uint64_t c = 0;
    int i;
    for (i = 0; i < P_BL; i++) {
        c += (uint64_t)x->d[i] + (uint64_t)y->d[i];
        r->d[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void P_bsub(P_big *r, const P_big *x, const P_big *y) { /* x >= y */
    int64_t b = 0;
    int i;
    for (i = 0; i < P_BL; i++) {
        int64_t t = (int64_t)x->d[i] - (int64_t)y->d[i] - b;
        if (t < 0) { t += ((int64_t)1 << 32); b = 1; } else b = 0;
        r->d[i] = (uint32_t)t;
    }
}

static void P_bmul(P_big *r, const P_big *x, uint32_t k) {
    uint64_t c = 0;
    int i;
    for (i = 0; i < P_BL; i++) {
        c += (uint64_t)x->d[i] * k;
        r->d[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void P_baddu(P_big *r, const P_big *x, uint32_t v) {
    uint64_t c = v;
    int i;
    for (i = 0; i < P_BL; i++) {
        c += (uint64_t)x->d[i];
        r->d[i] = (uint32_t)c;
        c >>= 32;
    }
}

static void P_bsubu(P_big *r, const P_big *x, uint32_t v) { /* x >= v */
    int64_t b = v;
    int i;
    for (i = 0; i < P_BL; i++) {
        int64_t t = (int64_t)x->d[i] - b;
        if (t < 0) { t += ((int64_t)1 << 32); b = 1; } else b = 0;
        r->d[i] = (uint32_t)t;
    }
}

static int P_bcmp(const P_big *x, const P_big *y) {
    int i;
    for (i = P_BL - 1; i >= 0; i--) {
        if (x->d[i] != y->d[i]) return x->d[i] < y->d[i] ? -1 : 1;
    }
    return 0;
}

/* x ~= mant * 2^e */
static long double P_bmant(const P_big *x, int *e) {
    int t = P_BL - 1, j;
    long double v = 0.0L;
    while (t > 0 && x->d[t] == 0) t--;
    for (j = t; j >= t - 2; j--) {
        v = v * 4294967296.0L;
        if (j >= 0) v += (long double)x->d[j];
    }
    *e = 32 * (t - 2);
    return v;
}

static void P_pushpop(uint32_t v) {
    if (P_cnt >= P_cap) {
        size_t nc = P_cap ? P_cap * 2 : 64;
        P_pop = (uint32_t *)realloc(P_pop, nc * sizeof(uint32_t));
        P_cap = nc;
    }
    P_pop[P_cnt++] = v;
}

static void P_extend(void) {
    if (P_cnt == 0) {
        P_pushpop(0);   /* unused slot 0 */
        P_pushpop(1);   /* wt(1) */
        P_pushpop(2);   /* wt(3) */
        P_bset(&P_lo, 3); P_bset(&P_mid, 5); P_bset(&P_hi, 9); P_bset(&P_m, 3);
        return;
    }
    long double theta = logl(3.0L) / logl(2.0L);
    P_big c, Ap, Am, t, cm1;
    P_badd(&c, &P_m, &P_m);
    P_badd(&t, &P_mid, &P_mid); P_badd(&Ap, &t, &P_hi);   /* A006046(c+1) */
    P_badd(&t, &P_lo, &P_lo);   P_badd(&Am, &t, &P_mid);  /* A006046(c-1) */
    long double delta;
    int e1, e2;
    if (P_bcmp(&Ap, &Am) >= 0) {
        P_bsub(&t, &Ap, &Am);
        long double m1 = P_bmant(&t, &e1), m2 = P_bmant(&Am, &e2);
        delta = (m1 == 0.0L) ? 0.0L : ldexpl(m1 / m2, e1 - e2);
    } else {
        P_bsub(&t, &Am, &Ap);
        long double m1 = P_bmant(&t, &e1), m2 = P_bmant(&Am, &e2);
        delta = -ldexpl(m1 / m2, e1 - e2);
    }
    P_bsubu(&cm1, &c, 1);
    long double mc = P_bmant(&cm1, &e1);
    long double eps = ldexpl(2.0L / mc, -e1);
    long double diff = log1pl(delta) - theta * log1pl(eps);
    uint32_t prev = P_pop[P_cnt - 1];
    if (diff < 0.0L) {
        P_pushpop(prev + 1);
        P_big nl, nh;
        P_bmul(&nl, &P_mid, 3); P_bmul(&nh, &P_hi, 3);
        P_lo = nl; P_mid = Ap; P_hi = nh;
        P_baddu(&P_m, &c, 1);
    } else {
        P_pushpop(prev);
        P_big nl, nh;
        P_bmul(&nl, &P_lo, 3); P_bmul(&nh, &P_mid, 3);
        P_lo = nl; P_mid = Am; P_hi = nh;
        P_m = cm1;
    }
}

seq_t a(idx_t n) {
    size_t k = (size_t)n;
    while (P_cnt <= k) P_extend();
    return (seq_t)P_pop[k];
}
