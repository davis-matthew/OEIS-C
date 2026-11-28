/*
 * A357507  a(n) = A005259(n)^5 * (A005259(n-1))^7.
 * https://oeis.org/A357507
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A005259(n)^5 * A005259(n-1)^7, where A005259(n) =
 *            Sum_{k=0..n} (binomial(n,k)*binomial(n+k,k))^2
 * Range:     u8 none, u16 n <= 1, u32 n <= 1, u64 n <= 2, u128 n <= 3,
 *            big any n
 * Validated: partial, pass, 6 terms through n = 6 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A005259_a(idx_t n) {
    seq_t t = 1;
    seq_t result = 1;
    for (idx_t k = 0; k < n; k++) {
        t = t * (seq_t)(n - k) / (seq_t)(k + 1);
        t = t * (seq_t)(n + k + 1) / (seq_t)(k + 1);
        result += t * t;
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t x = A005259_a(n);
    seq_t y = A005259_a(n - 1);
    seq_t x2 = x * x;
    seq_t x5 = x2 * x2 * x;
    seq_t y2 = y * y;
    seq_t y4 = y2 * y2;
    seq_t y7 = y4 * y2 * y;
    return x5 * y7;
}
