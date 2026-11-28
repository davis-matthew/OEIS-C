/*
 * A139129  Smallest term in A005244 having exactly n distinct representations
 *          A005244(i)*A005244(j)-1.
 * https://oeis.org/A139129
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = smallest A005244(m) with exactly n unordered pairs i<j
 *            such that A005244(i)*A005244(j)-1 = A005244(m); computed by a
 *            search over A005244 terms
 * Range:     u8 n <= 2, u16 n <= 7, u32 n <= 11, u64 n <= 11, u128 n <= 11,
 *            big any n
 * Validated: partial, pass, 12 terms through n = 11 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A5_zalloc_arr(idx_t len) {
    return mem_new(seq_t, (size_t)len);
}

static seq_t *A5_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static bool A5_seq_is_fixed_width(void)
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

static seq_t *A5_A = NULL;
static idx_t A5_len = 0, A5_cap = 0;
static idx_t *A5_Hi = NULL, *A5_Hj = NULL;
static idx_t A5_Hn = 0, A5_Hcap = 0;
static bool A5_fixed = false;
static seq_t A5_maxv;

static bool A5_h_less(idx_t x, idx_t y) {
    return A5_A[A5_Hi[x]] * A5_A[A5_Hj[x]] < A5_A[A5_Hi[y]] * A5_A[A5_Hj[y]];
}

static void A5_h_swap(idx_t x, idx_t y) {
    idx_t t = A5_Hi[x]; A5_Hi[x] = A5_Hi[y]; A5_Hi[y] = t;
    t = A5_Hj[x]; A5_Hj[x] = A5_Hj[y]; A5_Hj[y] = t;
}

static void A5_h_push(idx_t i, idx_t j) {
    if (A5_fixed && A5_A[j] > A5_maxv / A5_A[i]) return;
    if (A5_Hn == A5_Hcap) {
        A5_Hcap = A5_Hcap ? 2 * A5_Hcap : 64;
        A5_Hi = (idx_t *)realloc(A5_Hi, A5_Hcap * sizeof(idx_t));
        A5_Hj = (idx_t *)realloc(A5_Hj, A5_Hcap * sizeof(idx_t));
    }
    idx_t k = A5_Hn++;
    A5_Hi[k] = i; A5_Hj[k] = j;
    while (k > 0) {
        idx_t p = (k - 1) / 2;
        if (!A5_h_less(k, p)) break;
        A5_h_swap(k, p);
        k = p;
    }
}

static void A5_h_pop(void) {
    A5_Hn--;
    if (A5_Hn == 0) return;
    A5_Hi[0] = A5_Hi[A5_Hn]; A5_Hj[0] = A5_Hj[A5_Hn];
    idx_t k = 0;
    for (;;) {
        idx_t l = 2 * k + 1, r = l + 1, m = k;
        if (l < A5_Hn && A5_h_less(l, m)) m = l;
        if (r < A5_Hn && A5_h_less(r, m)) m = r;
        if (m == k) break;
        A5_h_swap(k, m);
        k = m;
    }
}

static void A5_append(seq_t v) {
    if (A5_len + 1 >= A5_cap) {
        idx_t nc = A5_cap * 2 + 16;
        A5_A = A5_grow_zero(A5_A, A5_cap, nc);
        A5_cap = nc;
    }
    A5_A[++A5_len] = v;
}

static seq_t A005244_a(idx_t n) {
    if (A5_A == NULL) {
        A5_fixed = A5_seq_is_fixed_width();
        if (A5_fixed) { seq_t z = 0; A5_maxv = z - 1; }
        A5_cap = 64;
        A5_A = A5_zalloc_arr(A5_cap);
        A5_len = 0;
        A5_append(2);
        A5_append(3);
        A5_h_push(1, 2);
    }
    while (A5_len < n) {
        if (A5_Hn == 0) return 0;
        idx_t i = A5_Hi[0], j = A5_Hj[0];
        seq_t v = A5_A[i] * A5_A[j] - 1;
        A5_h_pop();
        if (i + 1 < j) A5_h_push(i + 1, j);
        if (v > A5_A[A5_len]) {
            A5_append(v);
            A5_h_push(1, A5_len);
        }
    }
    return A5_A[n];
}

#define A139129_MAX 256
static seq_t A139129_res[A139129_MAX];
static bool A139129_found[A139129_MAX];
static idx_t A139129_next = 1;
static bool A139129_done = false;

static bool A139129_contains(idx_t hi, seq_t q) {
    idx_t lo = 1;
    while (lo <= hi) {
        idx_t mid = lo + (hi - lo) / 2;
        seq_t x = A005244_a(mid);
        if (x == q) return true;
        if (x < q) lo = mid + 1;
        else {
            if (mid == 0) break;
            hi = mid - 1;
        }
    }
    return false;
}

seq_t a(idx_t n) {
    if (n >= A139129_MAX) return 0;
    while (!A139129_found[n] && !A139129_done) {
        idx_t m = A139129_next;
        seq_t v = A005244_a(m);
        if (v == 0) { A139129_done = true; break; }
        seq_t w = v + 1;
        if (w == 0) { A139129_done = true; break; }
        idx_t cnt = 0;
        for (idx_t i = 1; i < m; i++) {
            seq_t ai = A005244_a(i);
            if (!(ai < w / ai)) break;
            if (w % ai == 0) {
                seq_t q = w / ai;
                if (q > ai && A139129_contains(m - 1, q)) cnt++;
            }
        }
        if (cnt < A139129_MAX && !A139129_found[cnt]) {
            A139129_found[cnt] = true;
            A139129_res[cnt] = v;
        }
        A139129_next = m + 1;
    }
    if (A139129_found[n]) return A139129_res[n];
    return 0;
}
