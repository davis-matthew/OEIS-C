/*
 * A122827  Number of independent generators of degree n of the algebra of
 *          Free quasi-symmetric functions (or Malvenuto-Reutenauer algebra of
 *          permutations) as a dendriform dialgebra (i.e., number of totally
 *          primitive elements).
 * https://oeis.org/A122827
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (n-2)*A003319(n-1) for n >= 2, a(1) = 1; A003319(m) = m!
 *            - Sum_{k=1..m-1} k!*A003319(m-k), A003319(0) = 1
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 20, u128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

#define A122827_MAX 10001

static seq_t A122827_memo[A122827_MAX];
static seq_t A122827_fact[A122827_MAX];
static idx_t A122827_len = 0;

static seq_t A003319_a(idx_t n) {
    if (n == 0) return (seq_t)1;
    if (n >= A122827_MAX) return (seq_t)0;

    if (A122827_len == 0) {
        A122827_fact[0] = (seq_t)1;
        A122827_memo[0] = (seq_t)1;
        A122827_len = 1;
    }

    while (A122827_len <= n) {
        idx_t i = A122827_len;
        A122827_fact[i] = A122827_fact[i - 1] * (seq_t)i;
        seq_t result = A122827_fact[i];
        for (idx_t k = 1; k < i; k++) {
            result -= A122827_fact[k] * A122827_memo[i - k];
        }
        A122827_memo[i] = result;
        A122827_len = i + 1;
    }

    return A122827_memo[n];
}

seq_t a(idx_t n) {
    if (n <= 1) return (seq_t)1;
    return ((seq_t)n - (seq_t)2) * A003319_a(n - 1);
}
