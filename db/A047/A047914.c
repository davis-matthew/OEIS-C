/*
 * A047914  Duplicate of A005480.
 * https://oeis.org/A047914
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = floor(4^(1/3) * 10^(n-1)) mod 10, i.e. the decimal
 *            expansion of the cube root of 4 (duplicate of A005480), computed
 *            digit by digit with an integer cube root
 * Range:     i8 n <= 36, i16 n <= 36, i32 n <= 36, i64 n <= 36, i128 n <= 36,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 36 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A005480_BN_BASE 1000000000ULL

typedef struct { uint32_t *v; size_t len, cap; } A005480_bn;

static void A005480_bn_res(A005480_bn *b, size_t n) {
    if (n > b->cap) {
        size_t c = b->cap ? b->cap : 16;
        while (c < n) c *= 2;
        b->v = (uint32_t *)realloc(b->v, c * sizeof(uint32_t));
        b->cap = c;
    }
}

static void A005480_bn_trim(A005480_bn *b) {
    while (b->len && b->v[b->len - 1] == 0) b->len--;
}

static void A005480_bn_mul_small(A005480_bn *dst, A005480_bn *src, uint32_t k) {
    size_t n = src->len, i;
    uint64_t c = 0;
    A005480_bn_res(dst, n + 1);
    for (i = 0; i < n; i++) {
        uint64_t x = (uint64_t)src->v[i] * k + c;
        dst->v[i] = (uint32_t)(x % A005480_BN_BASE);
        c = x / A005480_BN_BASE;
    }
    dst->len = n;
    if (c) dst->v[dst->len++] = (uint32_t)c;
    A005480_bn_trim(dst);
}

static void A005480_bn_add(A005480_bn *dst, const A005480_bn *a) {
    size_t m = dst->len > a->len ? dst->len : a->len, i;
    uint64_t c = 0;
    A005480_bn_res(dst, m + 1);
    for (i = dst->len; i < m; i++) dst->v[i] = 0;
    dst->len = m;
    for (i = 0; i < m; i++) {
        uint64_t x = (uint64_t)dst->v[i] + (i < a->len ? a->v[i] : 0) + c;
        if (x >= A005480_BN_BASE) { x -= A005480_BN_BASE; c = 1; } else c = 0;
        dst->v[i] = (uint32_t)x;
    }
    if (c) dst->v[dst->len++] = 1;
}

static void A005480_bn_add_small(A005480_bn *dst, uint32_t k) {
    size_t i = 0;
    uint64_t c = k;
    A005480_bn_res(dst, dst->len + 1);
    while (c) {
        uint64_t x;
        if (i == dst->len) dst->v[dst->len++] = 0;
        x = (uint64_t)dst->v[i] + c;
        dst->v[i] = (uint32_t)(x % A005480_BN_BASE);
        c = x / A005480_BN_BASE;
        i++;
    }
}

static void A005480_bn_sub(A005480_bn *dst, const A005480_bn *a) {
    size_t i;
    int64_t br = 0;
    for (i = 0; i < dst->len; i++) {
        int64_t x = (int64_t)dst->v[i] - (i < a->len ? (int64_t)a->v[i] : 0) - br;
        if (x < 0) { x += (int64_t)A005480_BN_BASE; br = 1; } else br = 0;
        dst->v[i] = (uint32_t)x;
    }
    A005480_bn_trim(dst);
}

static int A005480_bn_cmp(const A005480_bn *a, const A005480_bn *b) {
    size_t i;
    if (a->len != b->len) return a->len < b->len ? -1 : 1;
    for (i = a->len; i-- > 0;) {
        if (a->v[i] != b->v[i]) return a->v[i] < b->v[i] ? -1 : 1;
    }
    return 0;
}

static A005480_bn A005480_y, A005480_y2, A005480_r, A005480_A, A005480_B, A005480_t;
static unsigned char *A005480_digs = NULL;
static size_t A005480_ndig = 0, A005480_capdig = 0;

static void A005480_eval_t(uint32_t d) {
    A005480_bn_mul_small(&A005480_t, &A005480_B, d);
    A005480_bn_add(&A005480_t, &A005480_A);
    A005480_bn_mul_small(&A005480_t, &A005480_t, d);
    A005480_bn_add_small(&A005480_t, d * d * d);
}

static void A005480_next_digit(void) {
    uint32_t block = (A005480_ndig == 0) ? 4 : 0;
    uint32_t lo = 0, hi = 9, d;

    A005480_bn_mul_small(&A005480_r, &A005480_r, 1000);
    A005480_bn_add_small(&A005480_r, block);

    A005480_bn_mul_small(&A005480_A, &A005480_y2, 300);
    A005480_bn_mul_small(&A005480_B, &A005480_y, 30);

    while (lo < hi) {
        uint32_t mid = (lo + hi + 1) / 2;
        A005480_eval_t(mid);
        if (A005480_bn_cmp(&A005480_t, &A005480_r) <= 0) lo = mid; else hi = mid - 1;
    }
    d = lo;
    A005480_eval_t(d);
    A005480_bn_sub(&A005480_r, &A005480_t);

    A005480_bn_mul_small(&A005480_t, &A005480_y, 20 * d);
    A005480_bn_mul_small(&A005480_y2, &A005480_y2, 100);
    A005480_bn_add(&A005480_y2, &A005480_t);
    A005480_bn_add_small(&A005480_y2, d * d);

    A005480_bn_mul_small(&A005480_y, &A005480_y, 10);
    A005480_bn_add_small(&A005480_y, d);

    if (A005480_ndig == A005480_capdig) {
        A005480_capdig = A005480_capdig ? A005480_capdig * 2 : 256;
        A005480_digs = (unsigned char *)realloc(A005480_digs, A005480_capdig);
    }
    A005480_digs[A005480_ndig++] = (unsigned char)d;
}

static seq_t A005480_a(idx_t n) {
    while (A005480_ndig < (size_t)n) A005480_next_digit();
    return (seq_t)A005480_digs[n - 1];
}

seq_t a(idx_t n) {
    return A005480_a(n);
}
