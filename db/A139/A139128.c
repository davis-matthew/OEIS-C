/*
 * A139128  Number of distinct representations A005244(n) =
 *          A005244(i)*A005244(j)-1 with i < j.
 * https://oeis.org/A139128
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = #{(i,j): i<j, A005244(i)*A005244(j) - 1 = A005244(n)};
 *            A005244 generated with a min-heap, then divisors of A005244(n)+1
 *            are searched in it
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

static seq_t *P_zalloc_arr(idx_t len) {
    return mem_new(seq_t, (size_t)len);
}

static seq_t *P_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static bool P_seq_is_fixed_width(void)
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

static seq_t *P_A = NULL;
static idx_t P_A_len = 0, P_A_cap = 0;
static idx_t *P_H_i = NULL, *P_H_j = NULL;
static idx_t P_H_n = 0, P_H_cap = 0;
static bool P_fixed = false;
static seq_t P_maxv;

static bool P_h_less(idx_t x, idx_t y) {
    return P_A[P_H_i[x]] * P_A[P_H_j[x]] < P_A[P_H_i[y]] * P_A[P_H_j[y]];
}

static void P_h_swap(idx_t x, idx_t y) {
    idx_t t = P_H_i[x]; P_H_i[x] = P_H_i[y]; P_H_i[y] = t;
    t = P_H_j[x]; P_H_j[x] = P_H_j[y]; P_H_j[y] = t;
}

static void P_h_push(idx_t i, idx_t j) {
    if (P_fixed && P_A[j] > P_maxv / P_A[i]) return;
    if (P_H_n == P_H_cap) {
        P_H_cap = P_H_cap ? 2 * P_H_cap : 64;
        P_H_i = (idx_t *)realloc(P_H_i, P_H_cap * sizeof(idx_t));
        P_H_j = (idx_t *)realloc(P_H_j, P_H_cap * sizeof(idx_t));
    }
    idx_t k = P_H_n++;
    P_H_i[k] = i; P_H_j[k] = j;
    while (k > 0) {
        idx_t p = (k - 1) / 2;
        if (!P_h_less(k, p)) break;
        P_h_swap(k, p);
        k = p;
    }
}

static void P_h_pop(void) {
    P_H_n--;
    if (P_H_n == 0) return;
    P_H_i[0] = P_H_i[P_H_n]; P_H_j[0] = P_H_j[P_H_n];
    idx_t k = 0;
    for (;;) {
        idx_t l = 2 * k + 1, r = l + 1, m = k;
        if (l < P_H_n && P_h_less(l, m)) m = l;
        if (r < P_H_n && P_h_less(r, m)) m = r;
        if (m == k) break;
        P_h_swap(k, m);
        k = m;
    }
}

static void P_append(seq_t v) {
    if (P_A_len + 1 >= P_A_cap) {
        idx_t nc = P_A_cap * 2 + 16;
        P_A = P_grow_zero(P_A, P_A_cap, nc);
        P_A_cap = nc;
    }
    P_A[++P_A_len] = v;
}

static seq_t A005244_a(idx_t n) {
    if (P_A == NULL) {
        P_fixed = P_seq_is_fixed_width();
        if (P_fixed) { seq_t z = 0; P_maxv = z - 1; }
        P_A_cap = 64;
        P_A = P_zalloc_arr(P_A_cap);
        P_A_len = 0;
        P_append(2);
        P_append(3);
        P_h_push(1, 2);
    }
    while (P_A_len < n) {
        if (P_H_n == 0) return 0;
        idx_t i = P_H_i[0], j = P_H_j[0];
        seq_t v = P_A[i] * P_A[j] - 1;
        P_h_pop();
        if (i + 1 < j) P_h_push(i + 1, j);
        if (v > P_A[P_A_len]) {
            P_append(v);
            P_h_push(1, P_A_len);
        }
    }
    return P_A[n];
}

seq_t a(idx_t n) {
    seq_t v = A005244_a(n);
    if (v == 0) return 0;
    seq_t t = v + 1;
    seq_t cnt = 0;
    idx_t i;
    for (i = 1; i < n; i++) {
        seq_t ai = P_A[i];
        if (ai > t / ai) break;
        if (t % ai != 0) continue;
        seq_t q = t / ai;
        if (q <= ai) continue;
        idx_t lo = i + 1, hi = n - 1;
        while (lo <= hi) {
            idx_t mid = lo + (hi - lo) / 2;
            if (P_A[mid] == q) { cnt++; break; }
            if (P_A[mid] < q) lo = mid + 1;
            else {
                if (mid == 0) break;
                hi = mid - 1;
            }
        }
    }
    return cnt;
}
