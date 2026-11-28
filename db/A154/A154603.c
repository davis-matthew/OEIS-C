/*
 * A154603  Binomial transform of reduced tangent numbers (A002105).
 * https://oeis.org/A154603
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = Sum_{k=0..n} binomial(n,k)*b(k), b(k) = A002105((k+2)/2)
 *            if k even, else 0
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 16, u64 n <= 25, u128 n <= 41,
 *            big any n
 * Validated: full, pass, 301 terms through n = 300 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A002105_vals = NULL;
static seq_t *A002105_rowA = NULL;
static seq_t *A002105_rowB = NULL;
static idx_t A002105_cur = 0;
static idx_t A002105_cap = 0;

static seq_t *A002105_zalloc(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static void A002105_grow(idx_t newcap) {
    seq_t *nv = A002105_zalloc(newcap);
    seq_t *na = A002105_zalloc(newcap);
    seq_t *nb = A002105_zalloc(newcap);
    if (A002105_vals) {
        for (idx_t i = 0; i <= A002105_cur; i++) nv[i] = A002105_vals[i];
        for (idx_t i = 0; i < A002105_cur; i++) na[i] = A002105_rowA[i];
        mem_free(A002105_vals);
        mem_free(A002105_rowA);
        mem_free(A002105_rowB);
    }
    A002105_vals = nv;
    A002105_rowA = na;
    A002105_rowB = nb;
    A002105_cap = newcap;
}

static seq_t A002105_a(idx_t n) {
    if (n < 1) return (seq_t)0;
    if (A002105_cur == 0) {
        A002105_grow(n + 1 > 16 ? n + 1 : 16);
        A002105_vals[1] = 1;
        A002105_rowA[0] = 1;
        A002105_cur = 1;
    }
    if (n >= A002105_cap) {
        idx_t nc = A002105_cap * 2;
        if (nc < n + 1) nc = n + 1;
        A002105_grow(nc);
    }
    while (A002105_cur < n) {
        idx_t m = A002105_cur + 1;
        seq_t s = 0;
        for (idx_t j = 0; j + 1 < A002105_cur; j++) s += A002105_rowA[j];
        s = s * 2 + A002105_rowA[A002105_cur - 1];
        A002105_vals[m] = s;
        A002105_rowB[0] = s;
        A002105_rowB[1] = s * 2;
        for (idx_t j = 1; j + 1 < m; j++) {
            A002105_rowB[j + 1] = A002105_rowB[j] * 2 - A002105_rowB[j - 1] - A002105_rowA[j - 1] * 2;
        }
        seq_t *t = A002105_rowA;
        A002105_rowA = A002105_rowB;
        A002105_rowB = t;
        A002105_cur = m;
    }
    return A002105_vals[n];
}

seq_t a(idx_t n) {
    seq_t *row = mem_new(seq_t, (size_t)(n + 1));
    for (idx_t i = 0; i <= n; i++) row[i] = 0;
    row[0] = 1;
    /* build Pascal row n using additions only */
    for (idx_t r = 1; r <= n; r++) {
        for (idx_t k = r; k >= 1; k--) row[k] = row[k] + row[k - 1];
    }
    seq_t total = 0;
    for (idx_t k = 0; k <= n; k += 2) {
        total += row[k] * A002105_a((k + 2) / 2);
    }
    mem_free(row);
    return total;
}
