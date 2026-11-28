/*
 * A272657  Bisection of A003319: a(n) = A003319(2n+1).
 * https://oeis.org/A272657
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003319(2n+1), where A003319(m) = m! - Sum_{k=1..m-1}
 *            k!*A003319(m-k), A003319(0) = 1
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 5, u64 n <= 9, u128 n <= 16,
 *            big any n
 * Validated: full, pass, 201 terms through n = 200 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

#define A272657_MAX 10001

static seq_t A272657_memo[A272657_MAX];
static seq_t A272657_fact[A272657_MAX];
static idx_t A272657_len = 0;

static seq_t A003319_a(idx_t n) {
    if (n == 0) return (seq_t)1;
    if (n >= A272657_MAX) return (seq_t)0;

    if (A272657_len == 0) {
        A272657_fact[0] = (seq_t)1;
        A272657_memo[0] = (seq_t)1;
        A272657_len = 1;
    }

    while (A272657_len <= n) {
        idx_t i = A272657_len;
        A272657_fact[i] = A272657_fact[i - 1] * (seq_t)i;
        seq_t result = A272657_fact[i];
        for (idx_t k = 1; k < i; k++) {
            result -= A272657_fact[k] * A272657_memo[i - k];
        }
        A272657_memo[i] = result;
        A272657_len = i + 1;
    }

    return A272657_memo[n];
}

seq_t a(idx_t n) {
    return A003319_a(2 * n + 1);
}
