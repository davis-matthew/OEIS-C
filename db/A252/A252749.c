/*
 * A252749  Partial sums of A252748: a(0) = 0, a(n) = A252748(n) + a(n-1).
 * https://oeis.org/A252749
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(0) = 0; a(n) = a(n-1) + A003961(n) - 2*n, i.e. a(n) =
 *            Sum_{k=1..n} (A003961(k) - 2k)
 * Range:     i8 n <= 23, i16 n <= 223, i32 n <= 10000, i64 n <= 10000,
 *            i128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static seq_t A003961_a(uint64_t n) {
    seq_t result = 1;
    uint64_t m = n;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            while (m % p == 0) {
                m /= p;
                result *= (seq_t)q;
            }
        }
    }
    if (m > 1) {
        result *= (seq_t)next_prime(m);
    }
    return result;
}

seq_t a(idx_t n) {
    seq_t s = 0;
    for (uint64_t k = 1; k <= (uint64_t)n; k++) {
        s += A003961_a(k) - (seq_t)2 * (seq_t)k;
    }
    return s;
}
