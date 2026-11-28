/*
 * A330301  Number of chains of binary reflexive matrices of order n.
 * https://oeis.org/A330301
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007047(n^2-n), where A007047(0) = 1, A007047(m) =
 *            4*A000670(m) - 1 for m > 0, A000670(m) = Sum_{k=1..m}
 *            k!*Stirling2(m,k), T(m,k) = k*(T(m-1,k) + T(m-1,k-1)), T(0,0) =
 *            1
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 3, u64 n <= 4, u128 n <= 6,
 *            big any n
 * Validated: full, pass, 22 terms through n = 21 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A007047_alloc_zero(idx_t len) {
    seq_t *p = mem_new(seq_t, (size_t)len);
    for (idx_t i = 0; i < len; i++) p[i] = 0;
    return p;
}

static seq_t *A007047_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *A007047_row = NULL;
static idx_t A007047_row_m = 0;
static seq_t *A007047_res = NULL;
static idx_t A007047_res_len = 0;

static seq_t A007047_a(idx_t n) {
    if (A007047_res == NULL) {
        A007047_row = A007047_alloc_zero(1);
        A007047_row[0] = 1;
        A007047_row_m = 0;
        A007047_res = A007047_alloc_zero(1);
        A007047_res[0] = 1;
        A007047_res_len = 1;
    }
    if (n < A007047_res_len) return A007047_res[n];

    A007047_row = A007047_grow_zero(A007047_row, A007047_row_m + 1, n + 1);
    A007047_res = A007047_grow_zero(A007047_res, A007047_res_len, n + 1);

    while (A007047_row_m < n) {
        idx_t m = A007047_row_m + 1;
        idx_t k;
        seq_t sum = 0;
        for (k = m; k >= 1; k--)
            A007047_row[k] = (seq_t)k * (A007047_row[k] + A007047_row[k - 1]);
        A007047_row[0] = 0;
        A007047_row_m = m;
        for (k = 1; k <= m; k++) sum += A007047_row[k];
        A007047_res[m] = (seq_t)4 * sum - 1;
    }
    A007047_res_len = n + 1;
    return A007047_res[n];
}

seq_t a(idx_t n) {
    idx_t m = (n == 0) ? 0 : n * (n - 1);
    return A007047_a(m);
}
