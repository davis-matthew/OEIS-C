/*
 * A104984  Matrix inverse of triangle A104980.
 * https://oeis.org/A104984
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n, n) = 1, T(n+1, n) = -(n+1), T(n, k) = -A003319(n-k) for n-k
 *            >= 2, where A003319(m) = m! - Sum_{j=1..m-1} j!*A003319(m-j),
 *            A003319(0) = 1; a(n) reads the triangle T by rows
 * Range:     i8 n <= 20, i16 n <= 44, i32 n <= 90, i64 n <= 230,
 *            i128 n <= 594, big any n
 * Validated: full, pass, 1326 terms through n = 1325 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

#define A3319_MAX 10001

static seq_t A003319_memo[A3319_MAX];
static seq_t A003319_fact[A3319_MAX];
static idx_t A003319_len = 0;

static seq_t A003319_a(idx_t n) {
    if (n == 0) return (seq_t)1;
    if (n >= A3319_MAX) return (seq_t)0;

    if (A003319_len == 0) {
        A003319_fact[0] = (seq_t)1;
        A003319_memo[0] = (seq_t)1;
        A003319_len = 1;
    }

    while (A003319_len <= n) {
        idx_t i = A003319_len;
        A003319_fact[i] = A003319_fact[i - 1] * (seq_t)i;
        seq_t result = A003319_fact[i];
        for (idx_t k = 1; k < i; k++) {
            result -= A003319_fact[k] * A003319_memo[i - k];
        }
        A003319_memo[i] = result;
        A003319_len = i + 1;
    }

    return A003319_memo[n];
}

seq_t a(idx_t n) {
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) r++;
    idx_t k = n - r * (r + 1) / 2;
    if (k == r) return (seq_t)1;
    if (k + 1 == r) return -(seq_t)r;
    return -A003319_a(r - k);
}
