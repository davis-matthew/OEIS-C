/*
 * A113869  Coefficients in asymptotic expansion of probability that a random
 *          pair of elements from the alternating group A_k generates all of
 *          A_k.
 * https://oeis.org/A113869
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, nice
 * Formula:   a(0) = 1, a(1) = -1; for n >= 2, a(n) = - Sum_{i=1..n}
 *            A003319(i)*Stirling2(n-1, i-1), where A003319(n) = n! -
 *            Sum_{k=1..n-1} k!*A003319(n-k), A003319(0) = 1
 * Range:     i8 n <= 4, i16 n <= 7, i32 n <= 11, i64 n <= 18, i128 n <= 30,
 *            big any n
 * Validated: full, pass, 421 terms through n = 420 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

#define A3319_MAX 10001

static seq_t A003319_memo[A3319_MAX];
static seq_t A003319_fact[A3319_MAX];
static idx_t A003319_memo_len = 0;

static seq_t A003319_a(idx_t n) {
    if (n == 0) return (seq_t)1;
    if (n >= A3319_MAX) return (seq_t)0;

    if (A003319_memo_len == 0) {
        A003319_fact[0] = (seq_t)1;
        A003319_memo[0] = (seq_t)1;
        A003319_memo_len = 1;
    }

    while (A003319_memo_len <= n) {
        idx_t i = A003319_memo_len;
        A003319_fact[i] = A003319_fact[i - 1] * (seq_t)i;
        seq_t result = A003319_fact[i];
        for (idx_t k = 1; k < i; k++) {
            result -= A003319_fact[k] * A003319_memo[i - k];
        }
        A003319_memo[i] = result;
        A003319_memo_len = i + 1;
    }

    return A003319_memo[n];
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    idx_t sz = n + 1;
    seq_t *row = mem_new(seq_t, sz);
    /* row holds Stirling2(m, j), starting with m = 0 */
    row[0] = (seq_t)1;
    for (idx_t m = 1; m + 1 <= n; m++) {
        for (idx_t j = m; j >= 1; j--) {
            row[j] = (seq_t)j * row[j] + row[j - 1];
        }
        row[0] = (seq_t)0;
    }
    seq_t sum = (seq_t)0;
    for (idx_t i = 1; i <= n; i++) {
        sum += row[i - 1] * A003319_a(i);
    }
    mem_free(row);
    return -sum;
}
