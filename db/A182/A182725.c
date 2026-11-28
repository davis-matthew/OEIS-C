/*
 * A182725  Bisection of A005291.
 * https://oeis.org/A182725
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = A005291(2n-1), where A005291(m) = Sum_{j>=1} (-1)^(j+1) *
 *            (p2(m-T_j) - 2*p2(m-T_j-j) + p2(m-T_j-2j)), T_j = j*(j+1)/2, p2
 *            = A000712 (convolution of partition numbers)
 * Range:     u8 n <= 10, u16 n <= 16, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A182725_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *A182725_P = NULL;
static idx_t A182725_Plen = 0;

static void A182725_ensure_p(idx_t N) {
    if (N < A182725_Plen) return;
    idx_t newlen = A182725_Plen ? A182725_Plen : 16;
    while (newlen <= N) newlen *= 2;
    A182725_P = A182725_grow_zero(A182725_P, A182725_Plen, newlen);
    idx_t start = A182725_Plen;
    A182725_Plen = newlen;
    for (idx_t i = start; i < A182725_Plen; i++) {
        if (i == 0) { A182725_P[0] = 1; continue; }
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > i) break;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += A182725_P[i - g1];
                if (g2 <= i) pos += A182725_P[i - g2];
            } else {
                neg += A182725_P[i - g1];
                if (g2 <= i) neg += A182725_P[i - g2];
            }
        }
        A182725_P[i] = pos - neg;
    }
}

static seq_t A182725_p2(idx_t m) {
    seq_t s = 0;
    for (idx_t i = 0; i <= m; i++) s += A182725_P[i] * A182725_P[m - i];
    return s;
}

static seq_t A005291_a(idx_t n) {
    if (n < 1) return 0;
    A182725_ensure_p(n);
    seq_t pos = 0, neg = 0;
    for (idx_t j = 1;; j++) {
        idx_t T = j * (j + 1) / 2;
        if (T > n) break;
        bool odd = (j & 1) != 0;
        {
            seq_t v = A182725_p2(n - T);
            if (odd) pos += v; else neg += v;
        }
        if (T + j <= n) {
            seq_t v = A182725_p2(n - T - j);
            v += v;
            if (odd) neg += v; else pos += v;
        }
        if (T + 2 * j <= n) {
            seq_t v = A182725_p2(n - T - 2 * j);
            if (odd) pos += v; else neg += v;
        }
    }
    return pos - neg;
}

seq_t a(idx_t n) {
    if (n < 1) return 0;
    return A005291_a(2 * n - 1);
}
