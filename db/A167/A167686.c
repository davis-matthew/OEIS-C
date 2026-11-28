/*
 * A167686  Hankel transform of A003823.
 * https://oeis.org/A167686
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, sign
 * Formula:   a(n) = det(c(i+j))_{0<=i,j<=n} where c = A003823 (G.f. of c =
 *            (Sum_{k in Z} (-1)^k x^((5k+1)k/2)) / (Sum_{k in Z} (-1)^k
 *            x^((5k+3)k/2))). Computed by fraction-free Bareiss elimination
 *            with row pivoting
 * Range:     i8 n <= 95, i16 n <= 95, i32 n <= 95, i64 n <= 95, i128 n <= 95,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 95 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A003823_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static int A003823_theta_coef(long long i, long long c) {
    long long k;
    if (i == 0) return 1;
    for (k = 1;; k++) {
        long long ep = k * (5 * k + c) / 2;
        long long em = k * (5 * k - c) / 2;
        if (em > i) break;
        if (ep == i || em == i) return (k & 1) ? -1 : 1;
    }
    return 0;
}

static seq_t *A003823_memo = NULL;
static idx_t A003823_memo_len = 0;
static idx_t A003823_memo_done = 0;

static seq_t A003823_a(idx_t n) {
    if (n >= A003823_memo_len) {
        idx_t nl = A003823_memo_len ? A003823_memo_len : 64;
        while (nl <= n) nl *= 2;
        A003823_memo = A003823_grow_zero(A003823_memo, A003823_memo_len, nl);
        A003823_memo_len = nl;
    }
    if (A003823_memo_done == 0) {
        A003823_memo[0] = 1;
        A003823_memo_done = 1;
    }
    while (A003823_memo_done <= n) {
        long long i = (long long)A003823_memo_done;
        long long k;
        seq_t s = 0;
        int nc = A003823_theta_coef(i, 1);
        if (nc > 0) s += 1;
        else if (nc < 0) s -= 1;
        for (k = 1;; k++) {
            long long ep = k * (5 * k + 3) / 2;
            long long em = k * (5 * k - 3) / 2;
            int odd = (int)(k & 1);
            if (em > i) break;
            if (odd) s += A003823_memo[i - em];
            else s -= A003823_memo[i - em];
            if (ep <= i) {
                if (odd) s += A003823_memo[i - ep];
                else s -= A003823_memo[i - ep];
            }
        }
        A003823_memo[i] = s;
        A003823_memo_done++;
    }
    return A003823_memo[n];
}

seq_t a(idx_t n) {
    size_t m = (size_t)n + 1;
    size_t i, j, k, r;
    seq_t *M = mem_new(seq_t, m * m);
    seq_t prev = 1, res;
    int neg = 0;
    if (M == NULL) return 0;
    for (i = 0; i < m; i++)
        for (j = 0; j < m; j++)
            M[i * m + j] = A003823_a((idx_t)(i + j));
    for (k = 0; k + 1 < m; k++) {
        if (M[k * m + k] == 0) {
            for (r = k + 1; r < m; r++)
                if (M[r * m + k] != 0) break;
            if (r == m) {
                mem_free(M);
                return 0;
            }
            for (j = 0; j < m; j++) {
                seq_t t = M[k * m + j];
                M[k * m + j] = M[r * m + j];
                M[r * m + j] = t;
            }
            neg = !neg;
        }
        for (i = k + 1; i < m; i++)
            for (j = k + 1; j < m; j++)
                M[i * m + j] = (M[i * m + j] * M[k * m + k] - M[i * m + k] * M[k * m + j]) / prev;
        prev = M[k * m + k];
    }
    res = M[(m - 1) * m + (m - 1)];
    if (neg) res = -res;
    mem_free(M);
    return res;
}
