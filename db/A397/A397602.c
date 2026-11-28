/*
 * A397602  Row sums of A397603.
 * https://oeis.org/A397602
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   T(n,k) = T(n,k+1) + T(n-1,k), T(n,n) = A005043(n)^2, T(0,0) = 1;
 *            a(n) = Sum_{k=0..n} T(n,k)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 23, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 24 terms through n = 23 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A397602_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *A397602_memo = NULL;
static idx_t A397602_memo_len = 0;

static seq_t A397602_A005043(idx_t n) {
    if (n == 0) return 1;
    if (n == 1) return 0;
    if (A397602_memo_len == 0) {
        A397602_memo = A397602_grow_zero(A397602_memo, 0, 2);
        A397602_memo[0] = 1;
        A397602_memo[1] = 0;
        A397602_memo_len = 2;
    }
    if (n >= A397602_memo_len) {
        A397602_memo = A397602_grow_zero(A397602_memo, A397602_memo_len, n + 1);
        for (idx_t i = A397602_memo_len; i <= n; i++) {
            idx_t g = (i & 1) ? 2 : 1;
            seq_t p = (seq_t)((i - 1) / g);
            seq_t m = (seq_t)((i + 1) / g);
            seq_t q1 = A397602_memo[i - 1] / m, r1 = A397602_memo[i - 1] % m;
            seq_t q2 = A397602_memo[i - 2] / m, r2 = A397602_memo[i - 2] % m;
            seq_t q = 2 * q1 + 3 * q2 + (2 * r1 + 3 * r2) / m;
            A397602_memo[i] = p * q;
        }
        A397602_memo_len = n + 1;
    }
    return A397602_memo[n];
}

seq_t a(idx_t n) {
    seq_t *prev = mem_new(seq_t, (size_t)n + 1);
    seq_t *cur = mem_new(seq_t, (size_t)n + 1);
    prev[0] = 1;
    for (idx_t r = 1; r <= n; r++) {
        seq_t v = A397602_A005043(r);
        cur[r] = v * v;
        for (idx_t k = r; k-- > 0;) {
            cur[k] = cur[k + 1] + prev[k];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t sum = 0;
    for (idx_t k = 0; k <= n; k++) sum += prev[k];
    mem_free(prev);
    mem_free(cur);
    return sum;
}
