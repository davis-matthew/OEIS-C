/*
 * A320488  Inverse Euler transform of A004104.
 * https://oeis.org/A320488
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   inverse Euler transform of A004104 (b(0)=1): n*b(n) =
 *            Sum_{k=1..n} s(k)*b(n-k), s(k) = Sum_{d|k} d*c(d), so c(n) =
 *            (1/n) Sum_{d|n} mobius(n/d)*s(d); a(n) = c(n), a(0) = 1
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 11, u64 n <= 15, u128 n <= 20,
 *            big any n
 * Validated: full, pass, 51 terms through n = 50 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

typedef struct { uint32_t *d; int len; } a4_bn;

static int a4_bn_cap;

static void a4_bn_init(a4_bn *x) { x->d = (uint32_t *)calloc((size_t)a4_bn_cap, sizeof(uint32_t)); x->len = 0; }
static void a4_bn_set(a4_bn *x, uint32_t v) { x->len = 0; if (v) { x->d[0] = v; x->len = 1; } }
static void a4_bn_copy(a4_bn *x, const a4_bn *y) {
    if (y->len) memcpy(x->d, y->d, (size_t)y->len * sizeof(uint32_t));
    x->len = y->len;
}
static void a4_bn_muls(a4_bn *x, uint32_t m) {
    uint64_t c = 0; int i;
    if (m == 0) { x->len = 0; return; }
    for (i = 0; i < x->len; i++) { c += (uint64_t)x->d[i] * m; x->d[i] = (uint32_t)c; c >>= 32; }
    if (c) x->d[x->len++] = (uint32_t)c;
}
static void a4_bn_divs(a4_bn *x, uint32_t m) {
    uint64_t r = 0; int i;
    for (i = x->len - 1; i >= 0; i--) { r = (r << 32) | x->d[i]; x->d[i] = (uint32_t)(r / m); r %= m; }
    while (x->len && x->d[x->len - 1] == 0) x->len--;
}
static void a4_bn_add(a4_bn *x, const a4_bn *y) {
    uint64_t c = 0; int i;
    while (x->len < y->len) x->d[x->len++] = 0;
    for (i = 0; i < x->len; i++) {
        c += x->d[i];
        if (i < y->len) c += y->d[i];
        x->d[i] = (uint32_t)c; c >>= 32;
        if (i >= y->len && !c) break;
    }
    if (c) x->d[x->len++] = (uint32_t)c;
}
static void a4_bn_mul(a4_bn *z, const a4_bn *x, const a4_bn *y) {
    int i, j, lx = x->len, ly = y->len;
    if (!lx || !ly) { z->len = 0; return; }
    memset(z->d, 0, (size_t)(lx + ly) * sizeof(uint32_t));
    for (i = 0; i < lx; i++) {
        uint64_t c = 0, xi = x->d[i];
        for (j = 0; j < ly; j++) {
            c += xi * y->d[j] + z->d[i + j];
            z->d[i + j] = (uint32_t)c; c >>= 32;
        }
        z->d[i + ly] = (uint32_t)c;
    }
    z->len = lx + ly;
    while (z->len && z->d[z->len - 1] == 0) z->len--;
}
static void a4_bn_pow3(a4_bn *x, long e) {
    while (e >= 20) { a4_bn_muls(x, 3486784401u); e -= 20; }
    if (e > 0) { uint32_t p = 1; while (e--) p *= 3; a4_bn_muls(x, p); }
}

static int a4_gcdi(int x, int y) { while (y) { int t = x % y; x = y; y = t; } return x; }

static int a4_N;
static long *a4_xo;
static long a4_eE;
static int *a4_parts;
static int a4_np;
static a4_bn *a4_coefs;
static a4_bn *a4_g;
static a4_bn a4_tmp, a4_P, a4_T;

static void a4_leaf(const a4_bn *coef, int s) {
    int m = a4_N - s, j, b;
    a4_bn_set(&a4_g[0], 1);
    for (j = 1; j <= m; j++) {
        a4_bn_set(&a4_g[j], 0);
        a4_bn_set(&a4_P, 1);
        for (b = 1; b <= j; b += 2) {
            a4_bn_mul(&a4_tmp, &a4_P, &a4_g[j - b]);
            a4_bn_pow3(&a4_tmp, a4_xo[b]);
            a4_bn_add(&a4_g[j], &a4_tmp);
            if (b + 2 <= j) { a4_bn_muls(&a4_P, (uint32_t)(j - b)); a4_bn_muls(&a4_P, (uint32_t)(j - b - 1)); }
        }
    }
    a4_bn_mul(&a4_tmp, coef, &a4_g[m]);
    a4_bn_pow3(&a4_tmp, a4_eE);
    a4_bn_add(&a4_T, &a4_tmp);
}

static void a4_dfs(int maxa, int s, int depth) {
    int a, c, k, b;
    a4_leaf(&a4_coefs[depth], s);
    for (a = maxa; a >= 2; a -= 2) {
        int d = depth, cs = s, savenp = a4_np;
        long saveE = a4_eE;
        for (c = 1; cs + a <= a4_N; c++) {
            a4_bn_copy(&a4_coefs[d + 1], &a4_coefs[d]);
            for (k = 0; k < a; k++) a4_bn_muls(&a4_coefs[d + 1], (uint32_t)(a4_N - cs - k));
            a4_bn_divs(&a4_coefs[d + 1], (uint32_t)a);
            a4_bn_divs(&a4_coefs[d + 1], (uint32_t)c);
            a4_eE += (a - 2) / 2 + (a % 4 == 0 ? 1 : 0);
            for (k = 0; k < a4_np; k++) a4_eE += a4_gcdi(a, a4_parts[k]);
            a4_parts[a4_np++] = a;
            for (b = 1; b <= a4_N; b += 2) a4_xo[b] += a4_gcdi(a, b);
            cs += a; d++;
            a4_dfs(a - 2, cs, d);
        }
        for (b = 1; b <= a4_N; b += 2) a4_xo[b] -= (long)(c - 1) * a4_gcdi(a, b);
        a4_eE = saveE; a4_np = savenp;
    }
}

static seq_t A004104_a(idx_t n) {
    int nn = (int)n, i, ncoef;
    seq_t r = 0;
    a4_N = nn;
    a4_bn_cap = (nn * nn + 20 * nn + 64) / 32 + 4;
    a4_xo = (long *)calloc((size_t)nn + 2, sizeof(long));
    a4_parts = (int *)malloc(((size_t)nn + 1) * sizeof(int));
    a4_np = 0; a4_eE = 0;
    ncoef = nn / 2 + 2;
    a4_coefs = (a4_bn *)malloc((size_t)ncoef * sizeof(a4_bn));
    for (i = 0; i < ncoef; i++) a4_bn_init(&a4_coefs[i]);
    a4_g = (a4_bn *)malloc(((size_t)nn + 1) * sizeof(a4_bn));
    for (i = 0; i <= nn; i++) a4_bn_init(&a4_g[i]);
    a4_bn_init(&a4_tmp); a4_bn_init(&a4_P); a4_bn_init(&a4_T);

    a4_bn_set(&a4_coefs[0], 1);
    a4_bn_set(&a4_T, 0);
    a4_dfs(nn - (nn % 2), 0, 0);
    for (i = 2; i <= nn; i++) a4_bn_divs(&a4_T, (uint32_t)i);

    for (i = a4_T.len - 1; i >= 0; i--) {
        r = (seq_t)(r << 8); r = (seq_t)(r << 8);
        r = (seq_t)(r << 8); r = (seq_t)(r << 8);
        r += (seq_t)a4_T.d[i];
    }

    for (i = 0; i < ncoef; i++) free(a4_coefs[i].d);
    for (i = 0; i <= nn; i++) free(a4_g[i].d);
    free(a4_coefs); free(a4_g);
    free(a4_tmp.d); free(a4_P.d); free(a4_T.d);
    free(a4_xo); free(a4_parts);
    return r;
}

static int a4_mu(int m) {
    int res = 1, p;
    for (p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            m /= p;
            if (m % p == 0) return 0;
            res = -res;
        }
    }
    if (m > 1) res = -res;
    return res;
}

seq_t a(idx_t n) {
    int N = (int)n, k, j, d;
    seq_t *b, *s, pos, neg, res;
    if (n == 0) return 1;
    b = mem_new(seq_t, (size_t)N + 1);
    s = mem_new(seq_t, (size_t)N + 1);
    b[0] = 1;
    for (k = 1; k <= N; k++) b[k] = A004104_a((idx_t)k);
    for (k = 1; k <= N; k++) {
        seq_t acc = 0;
        for (j = 1; j < k; j++) acc += s[j] * b[k - j];
        s[k] = (seq_t)k * b[k] - acc;
    }
    pos = 0; neg = 0;
    for (d = 1; d <= N; d++) {
        if (N % d == 0) {
            int m = a4_mu(N / d);
            if (m > 0) pos += s[d];
            else if (m < 0) neg += s[d];
        }
    }
    res = (pos - neg) / (seq_t)N;
    mem_free(b);
    mem_free(s);
    return res;
}
