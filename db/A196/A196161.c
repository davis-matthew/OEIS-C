/*
 * A196161  Binomial transform of {A004111(n), n >= 1}.
 * https://oeis.org/A196161
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} binomial(n-1,k)*A004111(k+1), where
 *            A004111 is the number of rooted identity trees with n nodes
 *            (A004111(0)=0, A004111(1)=1)
 * Range:     u8 n <= 7, u16 n <= 12, u32 n <= 22, u64 n <= 40, u128 n <= 76,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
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

static bool A004111_seq_is_fixed_width(void)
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

static seq_t A004111_a(idx_t n) {
    if (A004111_seq_is_fixed_width()) {
        if (n > A004111_FIX_CAP) return 0;
        if (A004111_fx_a == NULL) A004111_build_fixed();
        return A004111_fx_a[n];
    }
    if (n >= A004111_b_have) A004111_ensure_big(n);
    return A004111_bA[n];
}

seq_t a(idx_t n) {
    idx_t m, i, j;
    seq_t *row;
    seq_t s;
    if (n < 1) return 0;
    m = n - 1;
    (void)A004111_a(n);
    row = mem_new(seq_t, (size_t)(m + 1));
    row[0] = 1;
    for (i = 1; i <= m; i++) {
        for (j = i; j >= 1; j--) row[j] += row[j - 1];
    }
    s = 0;
    for (j = 0; j <= m; j++) s += row[j] * A004111_a(j + 1);
    mem_free(row);
    return s;
}
