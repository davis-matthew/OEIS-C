/*
 * A272192  Decimal expansion of the radius of convergence of the generating
 *          function of A000625 (alcohol stereoisomers enumeration).
 * https://oeis.org/A272192
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   radius rho = 1/A239803 of A(x)=1+x*(A(x)^3+2*A(x^3))/3 (A000625
 *            g.f.); at the square-root singularity x*A^2=1 and
 *            A^2*(2A-3)=2*A(x^3). Solved by fixed-point iteration in bignum
 *            arithmetic; a(n) is the (n+1)-th decimal digit of rho
 * Range:     u8 n <= 101, u16 n <= 101, u32 n <= 101, u64 n <= 101,
 *            u128 n <= 101, big any n
 * Validated: partial, pass, 102 terms through n = 101 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef uint32_t u32_;
typedef uint64_t u64_;

static int bL, bF;
static u32_ *btmp;

static void b_zero(u32_ *r) { for (int i = 0; i < bL; i++) r[i] = 0; }
static void b_copy(u32_ *r, const u32_ *a) { for (int i = 0; i < bL; i++) r[i] = a[i]; }
static void b_int(u32_ *r, u32_ v) { b_zero(r); r[bF] = v; }
static int b_iszero(const u32_ *a) { for (int i = 0; i < bL; i++) if (a[i]) return 0; return 1; }
static int b_cmp(const u32_ *a, const u32_ *b) {
    for (int i = bL - 1; i >= 0; i--) {
        if (a[i] != b[i]) return a[i] < b[i] ? -1 : 1;
    }
    return 0;
}
static void b_add(u32_ *r, const u32_ *a, const u32_ *b) {
    u64_ c = 0;
    for (int i = 0; i < bL; i++) { u64_ s = (u64_)a[i] + b[i] + c; r[i] = (u32_)s; c = s >> 32; }
}
static void b_sub(u32_ *r, const u32_ *a, const u32_ *b) {
    int64_t br = 0;
    for (int i = 0; i < bL; i++) {
        int64_t s = (int64_t)a[i] - (int64_t)b[i] - br;
        if (s < 0) { s += ((int64_t)1 << 32); br = 1; } else br = 0;
        r[i] = (u32_)s;
    }
}
static void b_shr1(u32_ *r) {
    for (int i = 0; i < bL; i++) {
        r[i] = (r[i] >> 1) | (i + 1 < bL ? (r[i + 1] << 31) : 0);
    }
}
static void b_div3(u32_ *r, const u32_ *a) {
    u64_ rem = 0;
    for (int i = bL - 1; i >= 0; i--) {
        u64_ cur = (rem << 32) | a[i];
        r[i] = (u32_)(cur / 3);
        rem = cur % 3;
    }
}
static void b_mul(u32_ *r, const u32_ *a, const u32_ *b) {
    u32_ *t = btmp;
    for (int i = 0; i < 2 * bL; i++) t[i] = 0;
    for (int i = 0; i < bL; i++) {
        u64_ carry = 0;
        for (int j = 0; j < bL; j++) {
            u64_ cur = (u64_)t[i + j] + (u64_)a[i] * b[j] + carry;
            t[i + j] = (u32_)cur;
            carry = cur >> 32;
        }
        t[i + bL] = (u32_)carry;
    }
    for (int i = 0; i < bL; i++) r[i] = t[bF + i];
}

#define YLEV 16

/* evaluate A(y) into out, y small (< 0.1) */
static void eval_A(u32_ *out, const u32_ *y, u32_ **ys, u32_ *t, u32_ *u, u32_ *Aa, u32_ *C, u32_ *one) {
    int K = 0;
    b_copy(ys[0], y);
    while (!b_iszero(ys[K]) && K < YLEV - 1) {
        b_mul(t, ys[K], ys[K]);
        b_mul(ys[K + 1], t, ys[K]);
        K++;
    }
    b_copy(C, one);
    for (int lvl = K - 1; lvl >= 0; lvl--) {
        b_copy(Aa, one);
        for (int it = 0; it < 1000; it++) {
            b_mul(t, Aa, Aa);
            b_mul(t, t, Aa);
            b_add(u, C, C);
            b_add(t, t, u);
            b_div3(t, t);
            b_mul(t, t, ys[lvl]);
            b_add(t, t, one);
            if (b_cmp(t, Aa) == 0) break;
            b_copy(Aa, t);
        }
        b_copy(C, Aa);
    }
    b_copy(out, C);
}

static char *rho_digits = NULL;
static long rho_count = 0;

static void compute_digits(long M) {
    long D = M + 30;
    bF = (int)((D * 34 / 10) / 32) + 2;
    bL = bF + 1;
    btmp = (u32_ *)malloc(sizeof(u32_) * 2 * bL);
    u32_ *buf[40];
    for (int i = 0; i < 40; i++) buf[i] = (u32_ *)calloc(bL, sizeof(u32_));
    u32_ **ys = buf; /* 0..15 */
    u32_ *t = buf[16], *u = buf[17], *Aa = buf[18], *C = buf[19], *one = buf[20];
    u32_ *A = buf[21], *S = buf[22], *lo = buf[23], *hi = buf[24], *mid = buf[25];
    u32_ *x = buf[26], *y = buf[27], *B = buf[28], *T = buf[29], *three = buf[30];
    u32_ *oldA = buf[31], *g = buf[32], *m2 = buf[33];
    b_int(one, 1);
    b_int(three, 3);
    b_int(A, 1);
    A[bF - 1] = 3435973837u; /* 1.8 */
    int bits = 32 * bF + 2;
    for (int outer = 0; outer < 200; outer++) {
        b_mul(S, A, A);
        b_zero(lo);
        b_copy(hi, one);
        for (int k = 0; k < bits; k++) {
            b_add(mid, lo, hi);
            b_shr1(mid);
            b_mul(t, mid, S);
            if (b_cmp(t, one) <= 0) b_copy(lo, mid); else b_copy(hi, mid);
        }
        b_copy(x, lo);
        b_mul(t, x, x);
        b_mul(y, t, x);
        eval_A(B, y, ys, t, u, Aa, C, one);
        b_add(T, B, B);
        b_int(lo, 1); lo[bF - 1] = 0x80000000u;
        b_int(hi, 2); hi[bF - 1] = 0x80000000u;
        for (int k = 0; k < bits; k++) {
            b_add(mid, lo, hi);
            b_shr1(mid);
            b_mul(m2, mid, mid);
            b_add(g, mid, mid);
            b_sub(g, g, three);
            b_mul(g, m2, g);
            if (b_cmp(g, T) <= 0) b_copy(lo, mid); else b_copy(hi, mid);
        }
        b_copy(oldA, A);
        b_copy(A, lo);
        if (b_cmp(oldA, A) == 0) break;
    }
    /* digits of x */
    u32_ *f = (u32_ *)malloc(sizeof(u32_) * bF);
    for (int i = 0; i < bF; i++) f[i] = x[i];
    char *d = (char *)malloc((size_t)M);
    for (long s = 0; s < M; s++) {
        u64_ carry = 0;
        for (int i = 0; i < bF; i++) {
            u64_ cur = (u64_)f[i] * 10 + carry;
            f[i] = (u32_)cur;
            carry = cur >> 32;
        }
        d[s] = (char)carry;
    }
    free(f);
    for (int i = 0; i < 40; i++) free(buf[i]);
    free(btmp);
    if (rho_digits) free(rho_digits);
    rho_digits = d;
    rho_count = M;
}

seq_t a(idx_t n) {
    if ((long)n >= rho_count) {
        long M = (long)n + 1;
        M += M / 2 + 32;
        compute_digits(M);
    }
    return (seq_t)rho_digits[n];
}
