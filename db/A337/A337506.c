/*
 * A337506  Triangle read by rows where T(n,k) is the number of length-n
 *          sequences covering an initial interval of positive integers with k
 *          maximal anti-runs.
 * https://oeis.org/A337506
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(n,k) = A005649(n-k)*binomial(n-1,k-1) for k>0, T(0,0)=1,
 *            T(n,0)=0 for n>0; a(n) is T read by rows
 * Range:     u8 n <= 15, u16 n <= 36, u32 n <= 78, u64 n <= 190,
 *            u128 n <= 528, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A005649_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A005649_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *A005649_row = NULL;
static idx_t A005649_row_cap = 0;
static seq_t *A005649_vals = NULL;
static idx_t A005649_vals_len = 0;
static idx_t A005649_vals_cap = 0;

static void A005649_ensure_cap(idx_t need) {
    if (A005649_row == NULL) {
        idx_t c = need < 64 ? 64 : need;
        A005649_row = A005649_alloc_zero(c);
        A005649_row_cap = c;
        A005649_vals = A005649_alloc_zero(c);
        A005649_vals_cap = c;
        return;
    }
    if (need > A005649_row_cap) {
        idx_t c = A005649_row_cap * 2;
        if (c < need) c = need;
        A005649_row = A005649_grow_zero(A005649_row, A005649_row_cap, c);
        A005649_row_cap = c;
    }
    if (need > A005649_vals_cap) {
        idx_t c = A005649_vals_cap * 2;
        if (c < need) c = need;
        A005649_vals = A005649_grow_zero(A005649_vals, A005649_vals_cap, c);
        A005649_vals_cap = c;
    }
}

static seq_t A005649_a(idx_t n) {
    if (n < A005649_vals_len) return A005649_vals[n];
    A005649_ensure_cap(n + 1);
    while (A005649_vals_len <= n) {
        idx_t m = A005649_vals_len;
        if (m == 0) {
            A005649_row[0] = 1;
        } else {
            for (idx_t k = m; k >= 1; k--) {
                A005649_row[k] = (seq_t)k * (A005649_row[k - 1] + A005649_row[k]);
            }
            A005649_row[0] = 0;
        }
        seq_t s = 0;
        for (idx_t k = 0; k <= m; k++) {
            s += ((seq_t)k + 1) * A005649_row[k];
        }
        A005649_vals[m] = s;
        A005649_vals_len = m + 1;
    }
    return A005649_vals[n];
}

static seq_t T337506_binom(idx_t n, idx_t k) {
    if (k > n) return 0;
    if (k > n - k) k = n - k;
    seq_t r = 1;
    for (idx_t i = 0; i < k; i++) {
        r = r * ((seq_t)(n - i)) / ((seq_t)(i + 1));
    }
    return r;
}

seq_t a(idx_t n) {
    idx_t r = 0;
    idx_t start = 0;
    while (start + r + 1 <= n) {
        start += r + 1;
        r++;
    }
    idx_t k = n - start;
    if (k == 0) return (r == 0) ? (seq_t)1 : (seq_t)0;
    return A005649_a(r - k) * T337506_binom(r - 1, k - 1);
}
