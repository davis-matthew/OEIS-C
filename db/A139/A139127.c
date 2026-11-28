/*
 * A139127  Greatest preceding term in Hofstadter sequence A005244 that is a
 *          divisor of A005244(n)+1; a(1) = 1.
 * https://oeis.org/A139127
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A005244(n)+1)/A005244(k), where A005244(k) is the
 *            largest term with k < n that divides A005244(n)+1; a(1) = 1.
 *            Computed by generating A005244 with a heap and scanning down
 * Range:     u8 n <= 57, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A005244_zalloc_arr(idx_t len) {
    return mem_new(seq_t, (size_t)len);
}

static seq_t *A005244_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static bool A005244_seq_is_fixed_width(void)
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

static seq_t *A005244_A = NULL;
static idx_t A005244_A_len = 0, A005244_A_cap = 0;
static idx_t *A005244_H_i = NULL, *A005244_H_j = NULL;
static idx_t A005244_H_n = 0, A005244_H_cap = 0;
static bool A005244_fixed = false;
static seq_t A005244_maxv;

static bool A005244_h_less(idx_t x, idx_t y) {
    return A005244_A[A005244_H_i[x]] * A005244_A[A005244_H_j[x]] < A005244_A[A005244_H_i[y]] * A005244_A[A005244_H_j[y]];
}

static void A005244_h_swap(idx_t x, idx_t y) {
    idx_t t = A005244_H_i[x]; A005244_H_i[x] = A005244_H_i[y]; A005244_H_i[y] = t;
    t = A005244_H_j[x]; A005244_H_j[x] = A005244_H_j[y]; A005244_H_j[y] = t;
}

static void A005244_h_push(idx_t i, idx_t j) {
    if (A005244_fixed && A005244_A[j] > A005244_maxv / A005244_A[i]) return;
    if (A005244_H_n == A005244_H_cap) {
        A005244_H_cap = A005244_H_cap ? 2 * A005244_H_cap : 64;
        A005244_H_i = (idx_t *)realloc(A005244_H_i, A005244_H_cap * sizeof(idx_t));
        A005244_H_j = (idx_t *)realloc(A005244_H_j, A005244_H_cap * sizeof(idx_t));
    }
    idx_t k = A005244_H_n++;
    A005244_H_i[k] = i; A005244_H_j[k] = j;
    while (k > 0) {
        idx_t p = (k - 1) / 2;
        if (!A005244_h_less(k, p)) break;
        A005244_h_swap(k, p);
        k = p;
    }
}

static void A005244_h_pop(void) {
    A005244_H_n--;
    if (A005244_H_n == 0) return;
    A005244_H_i[0] = A005244_H_i[A005244_H_n]; A005244_H_j[0] = A005244_H_j[A005244_H_n];
    idx_t k = 0;
    for (;;) {
        idx_t l = 2 * k + 1, r = l + 1, m = k;
        if (l < A005244_H_n && A005244_h_less(l, m)) m = l;
        if (r < A005244_H_n && A005244_h_less(r, m)) m = r;
        if (m == k) break;
        A005244_h_swap(k, m);
        k = m;
    }
}

static void A005244_append(seq_t v) {
    if (A005244_A_len + 1 >= A005244_A_cap) {
        idx_t nc = A005244_A_cap * 2 + 16;
        A005244_A = A005244_grow_zero(A005244_A, A005244_A_cap, nc);
        A005244_A_cap = nc;
    }
    A005244_A[++A005244_A_len] = v;
}

static seq_t A005244_a(idx_t n) {
    if (A005244_A == NULL) {
        A005244_fixed = A005244_seq_is_fixed_width();
        if (A005244_fixed) { seq_t z = 0; A005244_maxv = z - 1; }
        A005244_A_cap = 64;
        A005244_A = A005244_zalloc_arr(A005244_A_cap);
        A005244_A_len = 0;
        A005244_append(2);
        A005244_append(3);
        A005244_h_push(1, 2);
    }
    while (A005244_A_len < n) {
        if (A005244_H_n == 0) return 0;
        idx_t i = A005244_H_i[0], j = A005244_H_j[0];
        seq_t v = A005244_A[i] * A005244_A[j] - 1;
        A005244_h_pop();
        if (i + 1 < j) A005244_h_push(i + 1, j);
        if (v > A005244_A[A005244_A_len]) {
            A005244_append(v);
            A005244_h_push(1, A005244_A_len);
        }
    }
    return A005244_A[n];
}

seq_t a(idx_t n) {
    if (n <= 1) return 1;
    seq_t T = A005244_a(n);
    if (T == 0) return 0;
    seq_t U = T + 1;
    idx_t k;
    for (k = n - 1; k >= 1; k--) {
        seq_t d = A005244_A[k];
        if (U % d == 0) return d;
    }
    return 1;
}
