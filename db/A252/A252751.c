/*
 * A252751  Partial sums of A252750: a(0) = 0; for >= 1: a(n) = A252750(n) +
 *          a(n-1).
 * https://oeis.org/A252751
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(0) = 0; a(n) = A252750(n) + a(n-1), where A252750(n) =
 *            A003961(A005940(n+1)) - 2*A005940(n+1)
 * Range:     i8 n <= 13, i16 n <= 93, i32 n <= 2031, i64 n <= 8191,
 *            i128 n <= 8191, big any n
 * Validated: full, pass, 8192 terms through n = 8191 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static seq_t A252750_a(idx_t n) {
    idx_t m = n;
    seq_t x = 1;
    seq_t y = 1;
    uint64_t p = 2;
    while (m > 0) {
        if (m & 1) {
            x *= (seq_t)p;
            y *= (seq_t)next_prime(p);
            m = (m - 1) / 2;
        } else {
            m /= 2;
            p = next_prime(p);
        }
    }
    return y - 2 * x;
}

seq_t a(idx_t n) {
    seq_t s = 0;
    idx_t k;
    for (k = 1; k <= n; k++) {
        s += A252750_a(k);
    }
    return s;
}
