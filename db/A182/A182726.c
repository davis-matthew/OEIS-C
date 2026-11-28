/*
 * A182726  Bisection of A005291.
 * https://oeis.org/A182726
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = A005291(2n), the even-indexed bisection of A005291, where
 *            A005291(m) = Sum_{j>=1} (-1)^(j+1) * (p2(m-T_j) - 2*p2(m-T_j-j)
 *            + p2(m-T_j-2j)), T_j = j*(j+1)/2 and p2 = A000712 (convolution
 *            square of the partition numbers)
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

static seq_t *A005291_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *A005291_P = NULL;
static idx_t A005291_Plen = 0;

static void A005291_ensure_p(idx_t N) {
    if (N < A005291_Plen) return;
    idx_t newlen = A005291_Plen ? A005291_Plen : 16;
    while (newlen <= N) newlen *= 2;
    A005291_P = A005291_grow_zero(A005291_P, A005291_Plen, newlen);
    idx_t start = A005291_Plen;
    A005291_Plen = newlen;
    for (idx_t i = start; i < A005291_Plen; i++) {
        if (i == 0) { A005291_P[0] = 1; continue; }
        seq_t pos = 0, neg = 0;
        for (idx_t k = 1;; k++) {
            idx_t g1 = k * (3 * k - 1) / 2;
            if (g1 > i) break;
            idx_t g2 = k * (3 * k + 1) / 2;
            if (k & 1) {
                pos += A005291_P[i - g1];
                if (g2 <= i) pos += A005291_P[i - g2];
            } else {
                neg += A005291_P[i - g1];
                if (g2 <= i) neg += A005291_P[i - g2];
            }
        }
        A005291_P[i] = pos - neg;
    }
}

static seq_t A005291_p2(idx_t m) {
    seq_t s = 0;
    for (idx_t i = 0; i <= m; i++) s += A005291_P[i] * A005291_P[m - i];
    return s;
}

static seq_t A005291_a(idx_t n) {
    if (n < 1) return 0;
    A005291_ensure_p(n);
    seq_t pos = 0, neg = 0;
    for (idx_t j = 1;; j++) {
        idx_t T = j * (j + 1) / 2;
        if (T > n) break;
        bool odd = (j & 1) != 0;
        {
            seq_t v = A005291_p2(n - T);
            if (odd) pos += v; else neg += v;
        }
        if (T + j <= n) {
            seq_t v = A005291_p2(n - T - j);
            v += v;
            if (odd) neg += v; else pos += v;
        }
        if (T + 2 * j <= n) {
            seq_t v = A005291_p2(n - T - 2 * j);
            if (odd) pos += v; else neg += v;
        }
    }
    return pos - neg;
}

seq_t a(idx_t n) {
    return A005291_a(2 * n);
}
