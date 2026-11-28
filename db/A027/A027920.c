/*
 * A027920  Least k such that 2nd elementary symmetric function of {1,2,...,k}
 *          >= 4th elementary symmetric function of {1,2,...,n}.
 * https://oeis.org/A027920
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = min{k: A000914(k) >= A000915(n-3)}; found by a linear
 *            search over k
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 25, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 54 terms through n = 57 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

static seq_t A000915_c8(idx_t m) {
    idx_t k, i;
    seq_t r;
    if (m < 8) return (seq_t)0;
    k = m - 8 < 8 ? m - 8 : 8;
    r = (seq_t)1;
    for (i = 0; i < k; i++) {
        r = r * (seq_t)(m - i);
        r = r / (seq_t)(i + 1);
    }
    return r;
}

static seq_t A000915_a(idx_t n) {
    seq_t r = (seq_t)24 * A000915_c8(n + 7);
    r += (seq_t)58 * A000915_c8(n + 6);
    r += (seq_t)22 * A000915_c8(n + 5);
    r += A000915_c8(n + 4);
    return r;
}

static seq_t A000914_a(idx_t n) {
    seq_t m = (seq_t)n;
    seq_t q = m * (m + 1) / 2;
    return q * (m + 2) * (3 * m + 5) / 12;
}

seq_t a(idx_t n) {
    seq_t target = A000915_a(n - 3);
    idx_t k = 0;
    while (A000914_a(k) < target) k++;
    return (seq_t)k;
}
