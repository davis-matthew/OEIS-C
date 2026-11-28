/*
 * A132382  Lower triangular array T(n,k) generator for group of arrays
 *          related to A001147 and A102625.
 * https://oeis.org/A132382
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl
 * Formula:   T(n,k) = binomial(n,k)*b(n-k), b(0) = 1, b(m) = -(2m-3)!! for m
 *            >= 1; a(n) is T read by rows, n = r(r+1)/2 + k
 * Range:     i8 n <= 20, i16 n <= 35, i32 n <= 54, i64 n <= 54, i128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A132382_binom(idx_t n, idx_t k)
{
    if (k > n - k) k = n - k;
    seq_t r = 1;
    for (idx_t i = 0; i < k; i++) {
        r = r * (seq_t)(n - i) / (seq_t)(i + 1);
    }
    return r;
}

static seq_t A132382_b(idx_t m)
{
    if (m == 0) return (seq_t)1;
    seq_t r = 1;
    for (idx_t i = 1; i + 1 <= m; i++) {
        r = r * (seq_t)(2 * i - 1);
    }
    return -r;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    idx_t start = 0;
    while (start + r + 1 <= n) {
        start += r + 1;
        r++;
    }
    idx_t k = n - start;
    return A132382_binom(r, k) * A132382_b(r - k);
}
