/*
 * A196118  Partial sums of A004111.
 * https://oeis.org/A196118
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} A004111(k), where A(x) = Sum a(n) x^n =
 *            x*Product_{n>=1} (1+x^n)^a(n), A004111(0)=0, A004111(1)=1
 * Range:     u8 n <= 10, u16 n <= 17, u32 n <= 30, u64 n <= 55, u128 n <= 104,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A004111_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static bool A004111_is_fixed_width(void)
{
    seq_t t = 1;
    int i;
    for (i = 0; i < 256; i++) {
        t *= 2;
        if (t == 0)
            return true;
    }
    return false;
}

static void A004111_div_one(seq_t *t, idx_t j, idx_t p) {
    idx_t i;
    for (i = 0; i < j; i++) {
        if (t[i] % p == 0) { t[i] /= p; return; }
    }
}

static seq_t A004111_binom_c(seq_t c, idx_t j, seq_t *t) {
    idx_t i, m, p, x;
    seq_t r;
    if (c < (seq_t)j) return 0;
    for (i = 0; i < j; i++) t[i] = c - (seq_t)i;
    for (m = 2; m <= j; m++) {
        x = m;
        for (p = 2; p * p <= x; p++)
            while (x % p == 0) { A004111_div_one(t, j, p); x /= p; }
        if (x > 1) A004111_div_one(t, j, x);
    }
    r = 1;
    for (i = 0; i < j; i++) r = r * t[i];
    return r;
}

#define A004111_FIX_CAP 200

static seq_t *A004111_fx_a = NULL;

static void A004111_build_fixed(void) {
    seq_t *P = A004111_grow_zero(NULL, 0, A004111_FIX_CAP + 1);
    seq_t *Q = A004111_grow_zero(NULL, 0, A004111_FIX_CAP + 1);
    seq_t *B = A004111_grow_zero(NULL, 0, A004111_FIX_CAP + 1);
    seq_t *t = A004111_grow_zero(NULL, 0, A004111_FIX_CAP + 1);
    idx_t k, i, j, jm;
    A004111_fx_a = A004111_grow_zero(NULL, 0, A004111_FIX_CAP + 1);
    P[0] = 1;
    A004111_fx_a[0] = 0;
    for (k = 1; k <= A004111_FIX_CAP; k++) {
        A004111_fx_a[k] = P[k - 1];
        jm = A004111_FIX_CAP / k;
        for (j = 0; j <= jm; j++) B[j] = A004111_binom_c(A004111_fx_a[k], j, t);
        for (i = 0; i <= A004111_FIX_CAP; i++) Q[i] = 0;
        for (i = 0; i <= A004111_FIX_CAP; i++) {
            if (P[i] == 0) continue;
            for (j = 0; j <= jm && i + j * k <= A004111_FIX_CAP; j++)
                Q[i + j * k] += P[i] * B[j];
        }
        for (i = 0; i <= A004111_FIX_CAP; i++) P[i] = Q[i];
    }
    mem_free(P); mem_free(Q); mem_free(B); mem_free(t);
}

static seq_t *A004111_bA = NULL, *A004111_bCP = NULL, *A004111_bCN = NULL;
static idx_t A004111_b_have = 0, A004111_b_cap = 0;

static void A004111_add_c(idx_t m) {
    idx_t d, e;
    for (d = 1; d * d <= m; d++) {
        if (m % d != 0) continue;
        e = m / d;
        if (e % 2 == 1) A004111_bCP[m] += (seq_t)d * A004111_bA[d]; else A004111_bCN[m] += (seq_t)d * A004111_bA[d];
        if (e != d) {
            if (d % 2 == 1) A004111_bCP[m] += (seq_t)e * A004111_bA[e]; else A004111_bCN[m] += (seq_t)e * A004111_bA[e];
        }
    }
}

static void A004111_ensure_big(idx_t n) {
    idx_t m, k;
    if (n + 1 > A004111_b_cap) {
        idx_t nc = (n + 1) * 2;
        A004111_bA = A004111_grow_zero(A004111_bA, A004111_b_cap, nc);
        A004111_bCP = A004111_grow_zero(A004111_bCP, A004111_b_cap, nc);
        A004111_bCN = A004111_grow_zero(A004111_bCN, A004111_b_cap, nc);
        A004111_b_cap = nc;
    }
    for (m = A004111_b_have; m <= n; m++) {
        if (m == 0) { A004111_bA[0] = 0; continue; }
        if (m == 1) { A004111_bA[1] = 1; A004111_add_c(1); continue; }
        {
            seq_t pos = 0, neg = 0;
            for (k = 1; k <= m - 1; k++) {
                pos += A004111_bCP[k] * A004111_bA[m - k];
                neg += A004111_bCN[k] * A004111_bA[m - k];
            }
            A004111_bA[m] = (pos - neg) / (seq_t)(m - 1);
        }
        A004111_add_c(m);
    }
    if (n + 1 > A004111_b_have) A004111_b_have = n + 1;
}

seq_t a(idx_t n) {
    seq_t s = 0;
    idx_t k;
    if (A004111_is_fixed_width()) {
        idx_t lim = n > A004111_FIX_CAP ? A004111_FIX_CAP : n;
        if (A004111_fx_a == NULL) A004111_build_fixed();
        for (k = 0; k <= lim; k++) s += A004111_fx_a[k];
        return s;
    }
    if (n >= A004111_b_have) A004111_ensure_big(n);
    for (k = 0; k <= n; k++) s += A004111_bA[k];
    return s;
}
