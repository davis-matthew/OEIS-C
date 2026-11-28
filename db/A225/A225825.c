/*
 * A225825  a(2n)=A001896(n). a(2n+1)=(-1)^n*A110501(n+1).
 * https://oeis.org/A225825
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(2n) = A001896(n); a(2n+1) = (-1)^n*A110501(n+1) = -G(2n+2),
 *            where G are the Genocchi numbers from 2x/(e^x+1) = Sum G(k)
 *            x^k/k!, i.e. G(0)=0, G(1)=1, G(k) = -(1/2)*Sum_{j<k} C(k,j)*G(j)
 *            for k>=2
 * Range:     i8 n <= 8, i16 n <= 11, i32 n <= 17, i64 n <= 29, i128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   bit_length_u64_to_u64, is_prime_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/bit_length_u64_to_u64.h"
#include "../utils/is_prime_u64.h"
#include "../utils/mem.h"

static void c1896_mul_small(uint32_t *x, size_t *len, uint32_t m) {
    uint64_t carry = 0;
    size_t i;
    for (i = 0; i < *len; i++) {
        uint64_t t = (uint64_t)x[i] * m + carry;
        x[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry) x[(*len)++] = (uint32_t)carry;
}

typedef struct {
    uint32_t *d;
    size_t len;
} c1896_num;

static c1896_num *c1896_T = NULL;
static idx_t c1896_N = 0;

static void c1896_lin(c1896_num *y, const c1896_num *x, uint64_t a, uint64_t b) {
    size_t L = y->len > x->len ? y->len : x->len;
    uint64_t carry = 0;
    size_t i;
    for (i = 0; i < L; i++) {
        uint64_t xi = i < x->len ? x->d[i] : 0;
        uint64_t yi = i < y->len ? y->d[i] : 0;
        uint64_t t = a * xi + b * yi + carry;
        y->d[i] = (uint32_t)t;
        carry = t >> 32;
    }
    if (carry) y->d[L++] = (uint32_t)carry;
    y->len = L;
}

static void c1896_build(idx_t N) {
    idx_t j, k;
    if (c1896_T) {
        for (j = 1; j <= c1896_N; j++) free(c1896_T[j].d);
        free(c1896_T);
    }
    c1896_T = (c1896_num *)malloc((size_t)(N + 1) * sizeof(c1896_num));
    for (j = 1; j <= N; j++) {
        uint64_t bits = 4 * (uint64_t)j + 2 * (uint64_t)j * bit_length_u64_to_u64(2 * (uint64_t)j);
        size_t cap = (size_t)(bits / 32 + 4);
        c1896_T[j].d = (uint32_t *)calloc(cap, sizeof(uint32_t));
        c1896_T[j].len = 0;
    }
    c1896_T[1].d[0] = 1;
    c1896_T[1].len = 1;
    for (k = 2; k <= N; k++) {
        memcpy(c1896_T[k].d, c1896_T[k - 1].d, c1896_T[k - 1].len * sizeof(uint32_t));
        c1896_T[k].len = c1896_T[k - 1].len;
        c1896_mul_small(c1896_T[k].d, &c1896_T[k].len, (uint32_t)(k - 1));
    }
    for (k = 2; k <= N; k++)
        for (j = k; j <= N; j++)
            c1896_lin(&c1896_T[j], &c1896_T[j - 1], (uint64_t)(j - k), (uint64_t)(j - k + 2));
    c1896_N = N;
}

static seq_t A001896_a(idx_t n) {
    uint64_t m, e;
    size_t np = 0, cap, len, ylen, zlen, dl, qL, i, j, ls;
    unsigned bs;
    uint32_t *x, *y, *z, *dv, *q, inv, d0;
    seq_t r;

    if (n == 0) return (seq_t)1;
    if (n > c1896_N) c1896_build(n + n / 4 + 16);

    m = 2 * (uint64_t)n;
    for (e = 1; e <= m; e++)
        if (m % e == 0 && is_prime_u64(e + 1)) np++;

    cap = c1896_T[n].len + 2 + np + (size_t)(m / 32) + 6;
    x = (uint32_t *)calloc(cap, sizeof(uint32_t));
    memcpy(x, c1896_T[n].d, c1896_T[n].len * sizeof(uint32_t));
    len = c1896_T[n].len;
    c1896_mul_small(x, &len, (uint32_t)m);
    for (e = 1; e <= m; e++)
        if (m % e == 0 && is_prime_u64(e + 1)) c1896_mul_small(x, &len, (uint32_t)(e + 1));

    y = (uint32_t *)calloc(cap, sizeof(uint32_t));
    ls = (size_t)((m - 1) / 32);
    bs = (unsigned)((m - 1) % 32);
    for (i = 0; i < len; i++) {
        uint64_t v = (uint64_t)x[i] << bs;
        y[i + ls] |= (uint32_t)v;
        y[i + ls + 1] |= (uint32_t)(v >> 32);
    }
    ylen = len + ls + 2;
    {
        uint64_t borrow = 0;
        for (i = 0; i < ylen; i++) {
            uint64_t xi = i < len ? x[i] : 0;
            uint64_t t = (uint64_t)y[i] - xi - borrow;
            y[i] = (uint32_t)t;
            borrow = (t >> 32) ? 1 : 0;
        }
    }
    while (ylen > 1 && y[ylen - 1] == 0) ylen--;

    ls = (size_t)(m / 32);
    bs = (unsigned)(m % 32);
    zlen = ylen > ls ? ylen - ls : 1;
    z = (uint32_t *)calloc(zlen + 1, sizeof(uint32_t));
    for (i = 0; i < zlen && i + ls < ylen; i++) {
        uint32_t lo = y[i + ls] >> bs;
        uint32_t hi = 0;
        if (bs && i + ls + 1 < ylen) hi = y[i + ls + 1] << (32 - bs);
        z[i] = lo | hi;
    }
    while (zlen > 1 && z[zlen - 1] == 0) zlen--;

    dl = (size_t)((m + 31) / 32);
    dv = (uint32_t *)malloc(dl * sizeof(uint32_t));
    for (i = 0; i < dl; i++) dv[i] = 0xFFFFFFFFu;
    if (m % 32) dv[dl - 1] = (uint32_t)((1u << (m % 32)) - 1u);
    d0 = dv[0];
    inv = d0;
    for (i = 0; i < 5; i++) inv *= 2u - d0 * inv;

    qL = zlen >= dl ? zlen - dl + 1 : 1;
    q = (uint32_t *)calloc(qL, sizeof(uint32_t));
    for (i = 0; i < qL; i++) {
        uint32_t qi = z[i] * inv;
        uint64_t carry = 0, borrow = 0;
        q[i] = qi;
        for (j = 0; i + j < zlen; j++) {
            uint64_t prod, t;
            if (j >= dl && carry == 0 && borrow == 0) break;
            prod = (j < dl ? (uint64_t)qi * dv[j] : 0) + carry;
            carry = prod >> 32;
            t = (uint64_t)z[i + j] - (uint32_t)prod - borrow;
            z[i + j] = (uint32_t)t;
            borrow = (t >> 32) ? 1 : 0;
        }
    }
    while (qL > 1 && q[qL - 1] == 0) qL--;

    r = (seq_t)0;
    for (i = qL; i-- > 0;) {
        r = r * 65536;
        r = r * 65536;
        r += (idx_t)q[i];
    }
    if (n & 1) r = -r;

    free(x);
    free(y);
    free(z);
    free(dv);
    free(q);
    return r;
}

/* Genocchi numbers cache: G[0..have-1], row = binomial row have-1 */
static seq_t *gen_G = NULL;
static seq_t *gen_row = NULL;
static idx_t gen_cap = 0;
static idx_t gen_have = 0;

static void gen_ensure(idx_t m) {
    idx_t n, k;
    if (m < gen_have) return;
    if (m + 1 > gen_cap) {
        idx_t nc = 2 * (m + 1) + 16;
        seq_t *ng = mem_new(seq_t, (size_t)nc);
        seq_t *nr = mem_new(seq_t, (size_t)nc);
        for (k = 0; k < gen_have; k++) {
            ng[k] = gen_G[k];
            nr[k] = gen_row[k];
        }
        if (gen_G) mem_free(gen_G);
        if (gen_row) mem_free(gen_row);
        gen_G = ng;
        gen_row = nr;
        gen_cap = nc;
    }
    if (gen_have == 0) {
        gen_G[0] = 0;
        gen_row[0] = 1;
        gen_have = 1;
    }
    for (n = gen_have; n <= m; n++) {
        seq_t s = 0;
        gen_row[n] = 0;
        for (k = n; k >= 1; k--) gen_row[k] = gen_row[k] + gen_row[k - 1];
        gen_row[0] = 1;
        if (n == 1) {
            gen_G[1] = 1;
        } else {
            for (k = 0; k < n; k++) {
                if (gen_G[k] != 0) s += gen_row[k] * gen_G[k];
            }
            gen_G[n] = -(s / 2);
        }
        gen_have = n + 1;
    }
}

seq_t a(idx_t n) {
    if ((n & 1) == 0) return A001896_a(n / 2);
    {
        idx_t m = n + 1; /* 2k+2 where n = 2k+1 */
        gen_ensure(m);
        return -gen_G[m];
    }
}
