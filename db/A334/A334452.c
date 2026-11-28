/*
 * A334452  Decimal expansion of Product_{k>=1} (1 - 1/A002145(k)^5).
 * https://oeis.org/A334452
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, cons
 * Formula:   a(n) = n-th digit of Product_{p prime, p==3 mod 4} (1 - 1/p^5),
 *            computed as ln P = (1/2) * Sum_{i>=0} 2^(-i) * ( ln beta(5*2^i)
 *            - ln zeta_odd(5*2^i) ), where beta is the Dirichlet beta
 *            function and zeta_odd(s) = zeta(s)*(1-2^-s). Fixed-point bignum
 *            arithmetic with Cohen-Villegas-Zagier acceleration
 * Range:     u8 n <= 105, u16 n <= 105, u32 n <= 105, u64 n <= 105,
 *            u128 n <= 105, big any n
 * Validated: partial, pass, 106 terms through n = 105 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

typedef uint32_t q_u32;
typedef uint64_t q_u64;

static int q_FL, q_TL;
static q_u32 *q_s1, *q_s2, *q_s3;

static q_u32 *q_new(void) { return (q_u32 *)calloc((size_t)q_TL, 4); }
static void q_cpy(q_u32 *r, const q_u32 *a) { for (int i = 0; i < q_TL; i++) r[i] = a[i]; }
static int q_neg_p(const q_u32 *a) { return (int)(a[q_TL - 1] >> 31); }
static int q_zero_p(const q_u32 *a) { for (int i = 0; i < q_TL; i++) if (a[i]) return 0; return 1; }
static void q_add(q_u32 *r, const q_u32 *a, const q_u32 *b) {
    q_u64 c = 0;
    for (int i = 0; i < q_TL; i++) { q_u64 t = (q_u64)a[i] + b[i] + c; r[i] = (q_u32)t; c = t >> 32; }
}
static void q_sub(q_u32 *r, const q_u32 *a, const q_u32 *b) {
    q_u64 br = 0;
    for (int i = 0; i < q_TL; i++) {
        q_u64 t = (q_u64)a[i] - (q_u64)b[i] - br;
        r[i] = (q_u32)t; br = t >> 63;
    }
}
static void q_negate(q_u32 *r, const q_u32 *a) {
    q_u64 c = 1;
    for (int i = 0; i < q_TL; i++) { q_u64 t = (q_u64)(q_u32)(~a[i]) + c; r[i] = (q_u32)t; c = t >> 32; }
}
static void q_set_int(q_u32 *r, int v) {
    for (int i = 0; i < q_TL; i++) r[i] = 0;
    r[q_FL] = (q_u32)v;
}
static void q_mul_u32(q_u32 *r, const q_u32 *a, q_u32 m) {
    q_u64 c = 0;
    for (int i = 0; i < q_TL; i++) { q_u64 t = (q_u64)a[i] * m + c; r[i] = (q_u32)t; c = t >> 32; }
}
static void q_div_u32(q_u32 *r, const q_u32 *a, q_u32 m) {
    int neg = q_neg_p(a);
    if (neg) q_negate(r, a); else if (r != a) q_cpy(r, a);
    q_u64 rem = 0;
    for (int i = q_TL - 1; i >= 0; i--) {
        q_u64 cur = (rem << 32) | r[i];
        r[i] = (q_u32)(cur / m);
        rem = cur % m;
    }
    if (neg) q_negate(r, r);
}
static void q_mul(q_u32 *r, const q_u32 *a, const q_u32 *b) {
    int na = q_neg_p(a), nb = q_neg_p(b);
    if (na) q_negate(q_s1, a); else q_cpy(q_s1, a);
    if (nb) q_negate(q_s2, b); else q_cpy(q_s2, b);
    for (int i = 0; i < 2 * q_TL; i++) q_s3[i] = 0;
    for (int i = 0; i < q_TL; i++) {
        if (q_s1[i] == 0) continue;
        q_u64 c = 0;
        for (int j = 0; j < q_TL; j++) {
            q_u64 t = (q_u64)q_s1[i] * q_s2[j] + q_s3[i + j] + c;
            q_s3[i + j] = (q_u32)t; c = t >> 32;
        }
        q_s3[i + q_TL] = (q_u32)c;
    }
    for (int k = 0; k < q_TL; k++) r[k] = q_s3[q_FL + k];
    if (na ^ nb) q_negate(r, r);
}
static void q_shr(q_u32 *a, int bits) {
    int ws = bits / 32, bs = bits % 32;
    for (int i = 0; i < q_TL; i++) {
        q_u32 lo = (i + ws < q_TL) ? a[i + ws] : 0;
        q_u32 hi = (i + ws + 1 < q_TL) ? a[i + ws + 1] : 0;
        a[i] = bs ? ((lo >> bs) | (hi << (32 - bs))) : lo;
    }
}
static void q_pow(q_u32 *r, const q_u32 *base, q_u64 e) {
    q_u32 *res = q_new(), *bs = q_new();
    q_set_int(res, 1);
    q_cpy(bs, base);
    while (e) {
        if (e & 1) q_mul(res, res, bs);
        e >>= 1;
        if (e) q_mul(bs, bs, bs);
    }
    q_cpy(r, res);
    free(res); free(bs);
}
static void q_pow_inv(q_u32 *r, q_u32 k, q_u64 e) {
    q_u32 *t = q_new();
    q_set_int(t, 1);
    q_div_u32(t, t, k);
    q_pow(r, t, e);
    free(t);
}
/* r = ln(v), v close to 1 */
static void q_ln1p(q_u32 *r, const q_u32 *v) {
    q_u32 *y = q_new(), *one = q_new(), *p = q_new(), *sum = q_new(), *q = q_new();
    q_set_int(one, 1);
    q_sub(y, v, one);
    q_cpy(p, y); q_cpy(sum, y);
    for (q_u32 k = 2; ; k++) {
        q_mul(p, p, y);
        if (q_zero_p(p)) break;
        q_div_u32(q, p, k);
        if (k & 1) q_add(sum, sum, q); else q_sub(sum, sum, q);
    }
    q_cpy(r, sum);
    free(y); free(one); free(p); free(sum); free(q);
}
static void q_exp(q_u32 *r, const q_u32 *x) {
    q_u32 *term = q_new(), *sum = q_new();
    q_set_int(term, 1); q_set_int(sum, 1);
    for (q_u32 k = 1; ; k++) {
        q_mul(term, term, x);
        q_div_u32(term, term, k);
        if (q_zero_p(term)) break;
        q_add(sum, sum, term);
    }
    q_cpy(r, sum);
    free(term); free(sum);
}
/* kind 0: sum (-1)^k (k+1)^-m ; kind 1: sum (-1)^k (2k+1)^-m */
static void q_cvz(q_u32 *r, q_u32 m, int kind, int n, const q_u32 *b0) {
    q_u32 *b = q_new(), *c = q_new(), *s = q_new(), *a = q_new();
    q_cpy(b, b0);
    q_set_int(c, -1);
    for (int k = 0; k < n; k++) {
        q_sub(c, b, c);
        q_u32 base = kind == 0 ? (q_u32)(k + 1) : (q_u32)(2 * k + 1);
        q_pow_inv(a, base, m);
        if (q_zero_p(a)) break;
        q_mul(a, a, c);
        q_add(s, s, a);
        q_mul_u32(b, b, (q_u32)(2 * ((q_u64)n * n - (q_u64)k * k)));
        q_negate(b, b);
        q_div_u32(b, b, (q_u32)((q_u64)(2 * k + 1) * (q_u64)(k + 1)));
    }
    q_cpy(r, s);
    free(b); free(c); free(s); free(a);
}

static void q_compute(char *out, int count) {
    int Dg = count + 30;
    int ncv = (Dg * 134) / 100 + 8;
    int Wd = Dg + (ncv * 77) / 100 + 20;
    q_FL = (Wd * 100) / 963 + 2;
    q_TL = q_FL + 1;
    q_s1 = (q_u32 *)calloc((size_t)q_TL, 4);
    q_s2 = (q_u32 *)calloc((size_t)q_TL, 4);
    q_s3 = (q_u32 *)calloc((size_t)(2 * q_TL), 4);

    q_u32 *x = q_new(), *t = q_new(), *h = q_new(), *u = q_new(), *un = q_new(), *b0 = q_new();
    q_set_int(x, 35); q_div_u32(x, x, 100);
    int its = 0;
    for (long bits = 1; bits < 32L * q_FL; bits *= 2) its++;
    its += 3;
    for (int i = 0; i < its; i++) {
        q_mul(t, x, x);
        q_mul_u32(t, t, 8);
        q_set_int(h, 3);
        q_sub(t, h, t);
        q_mul(x, x, t);
        q_div_u32(x, x, 2);
    }
    q_mul_u32(x, x, 8);          /* sqrt(8) */
    q_set_int(h, 3);
    q_sub(u, h, x);              /* 3 - sqrt(8) */
    q_pow(un, u, (q_u64)ncv);
    q_mul_u32(b0, un, 2);
    q_negate(b0, b0);

    q_u32 *acc = q_new(), *vb = q_new(), *vz = q_new(), *lb = q_new(), *lz = q_new();
    q_u32 *eta = q_new(), *zt = q_new(), *tt = q_new(), *a = q_new(), *one = q_new();
    q_set_int(one, 1);
    for (int i = 0; i < 28; i++) {
        q_u32 m = 5u << i;
        if ((q_u64)m * 3 >= (q_u64)Dg) {
            q_u32 *yb = q_new(), *yz = q_new();
            for (q_u32 n = 3; ; n += 2) {
                q_pow_inv(a, n, m);
                if (q_zero_p(a)) break;
                q_add(yz, yz, a);
                if (n % 4 == 1) q_add(yb, yb, a); else q_sub(yb, yb, a);
            }
            q_add(vb, one, yb);
            q_add(vz, one, yz);
            free(yb); free(yz);
        } else {
            q_cvz(vb, m, 1, ncv, b0);
            q_cvz(eta, m, 0, ncv, b0);
            q_cpy(zt, eta);
            q_cpy(tt, eta);
            for (;;) {
                q_shr(tt, (int)m - 1);
                if (q_zero_p(tt)) break;
                q_add(zt, zt, tt);
            }
            q_cpy(tt, zt);
            q_shr(tt, (int)m);
            q_sub(vz, zt, tt);
        }
        q_ln1p(lb, vb);
        q_ln1p(lz, vz);
        q_sub(lb, lb, lz);
        q_div_u32(lb, lb, 1u << (i + 1));
        if (q_zero_p(lb)) break;
        q_add(acc, acc, lb);
    }
    q_u32 *B = q_new();
    q_exp(B, acc);
    q_u32 *f = q_new();
    for (int j = 0; j < q_FL; j++) f[j] = B[j];
    for (int i = 0; i < count; i++) {
        q_u64 carry = 0;
        for (int j = 0; j < q_FL; j++) {
            q_u64 tv = (q_u64)f[j] * 10 + carry;
            f[j] = (q_u32)tv; carry = tv >> 32;
        }
        out[i] = (char)carry;
    }
    free(x); free(t); free(h); free(u); free(un); free(b0);
    free(acc); free(vb); free(vz); free(lb); free(lz);
    free(eta); free(zt); free(tt); free(a); free(one); free(B); free(f);
    free(q_s1); free(q_s2); free(q_s3);
}

static char *q_digs = NULL;
static idx_t q_have = 0;

seq_t a(idx_t n) {
    if (n >= q_have) {
        idx_t count = n + 1;
        if (count < 2 * q_have) count = 2 * q_have;
        if (count < 64) count = 64;
        char *buf = (char *)malloc((size_t)count);
        q_compute(buf, (int)count);
        if (q_digs) free(q_digs);
        q_digs = buf;
        q_have = count;
    }
    return (seq_t)q_digs[n];
}
