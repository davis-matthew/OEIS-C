/*
 * A399330  The binomial matrix of the Riordan numbers, square array read by
 *          ascending antidiagonals.
 * https://oeis.org/A399330
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   A(n,k) = Sum_{m=0..d} binomial(d,m)*s^(d-m)*R(p+m), d=|n-k|,
 *            p=min(n,k), s=1 if k<=n else -1, R=A005043; read by
 *            antidiagonals: a(i) with D(D+1)/2<=i, k=i-D(D+1)/2, n=D-k
 * Range:     i8 n <= 20, i16 n <= 65, i32 n <= 65, i64 n <= 65, i128 n <= 65,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 65 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static seq_t *A005043_grow_zero(seq_t *old, idx_t oldlen, idx_t newlen) {
    seq_t *p = mem_new(seq_t, (size_t)newlen);
    if (p == NULL) return NULL;
    mem_set(p, 0, (size_t)newlen * sizeof(seq_t));
    if (old != NULL) {
        mem_copy(p, old, (size_t)oldlen * sizeof(seq_t));
        mem_free(old);
    }
    return p;
}

static seq_t *A005043_memo = NULL;
static idx_t A005043_memo_len = 0;

static seq_t A005043_a(idx_t n) {
    if (n == 0) return 1;
    if (n == 1) return 0;

    if (A005043_memo_len == 0) {
        A005043_memo = A005043_grow_zero(A005043_memo, 0, 2);
        A005043_memo[0] = 1;
        A005043_memo[1] = 0;
        A005043_memo_len = 2;
    }
    if (n >= A005043_memo_len) {
        A005043_memo = A005043_grow_zero(A005043_memo, A005043_memo_len, n + 1);
        for (idx_t i = A005043_memo_len; i <= n; i++) {
            idx_t g = (i & 1) ? 2 : 1;
            seq_t p = (seq_t)((i - 1) / g);
            seq_t m = (seq_t)((i + 1) / g);
            seq_t q1 = A005043_memo[i - 1] / m, r1 = A005043_memo[i - 1] % m;
            seq_t q2 = A005043_memo[i - 2] / m, r2 = A005043_memo[i - 2] % m;
            seq_t q = 2 * q1 + 3 * q2 + (2 * r1 + 3 * r2) / m;
            A005043_memo[i] = p * q;
        }
        A005043_memo_len = n + 1;
    }
    return A005043_memo[n];
}

seq_t a(idx_t i) {
    idx_t D = 0;
    while ((D + 1) * (D + 2) / 2 <= i) D++;
    idx_t k = i - D * (D + 1) / 2;
    idx_t n = D - k;
    idx_t d, p;
    int neg;
    if (k <= n) { d = n - k; p = k; neg = 0; }
    else { d = k - n; p = n; neg = 1; }
    seq_t c = 1;
    seq_t sum = 0;
    for (idx_t m = 0; m <= d; m++) {
        seq_t term = c * A005043_a(p + m);
        if (neg && ((d - m) & 1)) sum -= term;
        else sum += term;
        c = c * (seq_t)(d - m) / (seq_t)(m + 1);
    }
    return sum;
}
