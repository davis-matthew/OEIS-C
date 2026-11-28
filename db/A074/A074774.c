/*
 * A074774  a(n) = A005148(n)/8^(b(n)-1) where b(n) denotes the number of 1's
 *          in the binary representation of n.
 * https://oeis.org/A074774
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005148(n)/8^(b(n)-1), b(n) = number of 1's in binary n.
 *            A005148(n) = (1/24)*C(2n,n)*(16^n - C(2n,n)^2) - Sum_{i=0..n-1}
 *            C(2n-2i,n-i)^3 * A005148(i), A005148(0)=0. Big seq_t: exact.
 *            Fixed-width seq_t: A005148 is computed mod 2^192 so the division
 *            by a power of 2 stays exact
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 7, u64 n <= 12, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "../utils/mem.h"

/* ---------- exact path (arbitrary precision seq_t) ---------- */

static seq_t *A_av = NULL;
static seq_t *A_cb = NULL;
static seq_t *A_c3 = NULL;
static idx_t A_done = 0;
static idx_t A_cap = 0;
static seq_t A_p4 = 1;

static seq_t *A_grow(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (old != NULL) {
        idx_t i;
        for (i = 0; i < oldlen; i++) p[i] = old[i];
        mem_free(old);
    }
    return p;
}

static void A_ensure(idx_t need) {
    idx_t nc;
    if (need <= A_cap) return;
    nc = A_cap ? A_cap : 64;
    while (nc < need) nc *= 2;
    A_av = A_grow(A_av, A_cap, nc);
    A_cb = A_grow(A_cb, A_cap, nc);
    A_c3 = A_grow(A_c3, A_cap, nc);
    A_cap = nc;
}

static seq_t A005148_a(idx_t n) {
    idx_t k, i;
    A_ensure(n + 1);
    for (k = A_done; k <= n; k++) {
        if (k == 0) {
            A_cb[0] = 1;
            A_c3[0] = 1;
            A_av[0] = 0;
            A_p4 = 1;
        } else {
            seq_t h, f1, f2, e, s;
            A_cb[k] = A_cb[k - 1] * (seq_t)(4 * k - 2) / (seq_t)k;
            A_c3[k] = A_cb[k] * A_cb[k] * A_cb[k];
            A_p4 = A_p4 * 4;
            h = A_cb[k] / 2;
            f1 = (A_p4 - A_cb[k]) / 2;
            f2 = (A_p4 + A_cb[k]) / 2;
            e = h * f1 * f2 / 3;
            s = 0;
            for (i = 1; i < k; i++)
                s = s + A_c3[k - i] * A_av[i];
            A_av[k] = e - s;
        }
        A_done = k + 1;
    }
    return A_av[n];
}

/* ---------- fixed-width path: 192-bit modular arithmetic ---------- */

#define BL 6
typedef struct { uint32_t d[BL]; } bigm;

static void bm_set(bigm *r, uint32_t v) {
    int i;
    r->d[0] = v;
    for (i = 1; i < BL; i++) r->d[i] = 0;
}

static void bm_add(const bigm *x, const bigm *y, bigm *r) {
    uint64_t c = 0;
    int i;
    for (i = 0; i < BL; i++) {
        uint64_t t = (uint64_t)x->d[i] + y->d[i] + c;
        r->d[i] = (uint32_t)t;
        c = t >> 32;
    }
}

static void bm_sub(const bigm *x, const bigm *y, bigm *r) {
    int64_t b = 0;
    int i;
    for (i = 0; i < BL; i++) {
        int64_t t = (int64_t)x->d[i] - (int64_t)y->d[i] - b;
        if (t < 0) { t += ((int64_t)1 << 32); b = 1; } else b = 0;
        r->d[i] = (uint32_t)t;
    }
}

static void bm_mul(const bigm *x, const bigm *y, bigm *r) {
    uint32_t out[BL];
    int i, j;
    for (i = 0; i < BL; i++) out[i] = 0;
    for (i = 0; i < BL; i++) {
        uint64_t c = 0;
        for (j = 0; i + j < BL; j++) {
            uint64_t t = (uint64_t)x->d[i] * y->d[j] + out[i + j] + c;
            out[i + j] = (uint32_t)t;
            c = t >> 32;
        }
    }
    for (i = 0; i < BL; i++) r->d[i] = out[i];
}

static void bm_mulsmall(bigm *x, uint32_t m) {
    uint64_t c = 0;
    int i;
    for (i = 0; i < BL; i++) {
        uint64_t t = (uint64_t)x->d[i] * m + c;
        x->d[i] = (uint32_t)t;
        c = t >> 32;
    }
}

static void bm_divsmall(bigm *x, uint32_t m) {
    uint64_t rem = 0;
    int i;
    for (i = BL - 1; i >= 0; i--) {
        uint64_t cur = (rem << 32) | x->d[i];
        x->d[i] = (uint32_t)(cur / m);
        rem = cur % m;
    }
}

static void bm_shr1(bigm *x) {
    int i;
    for (i = 0; i < BL; i++) {
        x->d[i] >>= 1;
        if (i + 1 < BL) x->d[i] |= (x->d[i + 1] & 1u) << 31;
    }
}

static seq_t A_fixed(idx_t n, unsigned sh) {
    bigm *cb, *c3, *av;
    bigm p4, inv3, res;
    idx_t k, i;
    int t;
    seq_t r;
    cb = (bigm *)malloc(sizeof(bigm) * (size_t)(n + 1));
    c3 = (bigm *)malloc(sizeof(bigm) * (size_t)(n + 1));
    av = (bigm *)malloc(sizeof(bigm) * (size_t)(n + 1));
    for (t = 0; t < BL; t++) inv3.d[t] = 0xAAAAAAAAu;
    inv3.d[0] = 0xAAAAAAABu;
    bm_set(&cb[0], 1);
    bm_set(&c3[0], 1);
    bm_set(&av[0], 0);
    bm_set(&p4, 1);
    for (k = 1; k <= n; k++) {
        bigm h, f1, f2, e, s, tmp;
        cb[k] = cb[k - 1];
        bm_mulsmall(&cb[k], (uint32_t)(4 * k - 2));
        bm_divsmall(&cb[k], (uint32_t)k);
        bm_mul(&cb[k], &cb[k], &tmp);
        bm_mul(&tmp, &cb[k], &c3[k]);
        bm_mulsmall(&p4, 4);
        h = cb[k];
        bm_shr1(&h);
        bm_sub(&p4, &cb[k], &f1);
        bm_shr1(&f1);
        bm_add(&p4, &cb[k], &f2);
        bm_shr1(&f2);
        bm_mul(&h, &f1, &tmp);
        bm_mul(&tmp, &f2, &e);
        bm_mul(&e, &inv3, &tmp);
        e = tmp;
        bm_set(&s, 0);
        for (i = 1; i < k; i++) {
            bm_mul(&c3[k - i], &av[i], &tmp);
            bm_add(&s, &tmp, &s);
        }
        bm_sub(&e, &s, &av[k]);
    }
    res = av[n];
    free(cb); free(c3); free(av);
    while (sh--) bm_shr1(&res);
    r = 0;
    for (t = BL * 4 - 1; t >= 0; t--) {
        uint32_t byte = (res.d[t / 4] >> (8 * (t % 4))) & 255u;
        r = (seq_t)((r << 8) | (seq_t)byte);
    }
    return r;
}

static bool A_is_fixed(void) {
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0) return true;
    }
    return false;
}

seq_t a(idx_t n) {
    unsigned b = 0, j;
    idx_t m = n;
    while (m) { b += (unsigned)(m & 1); m >>= 1; }
    if (b == 0) return 0;
    if (A_is_fixed()) {
        return A_fixed(n, 3 * (b - 1));
    } else {
        seq_t v = A005148_a(n);
        for (j = 1; j < b; j++) v = v / 8;
        return v;
    }
}
