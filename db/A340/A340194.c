/*
 * A340194  a(n) = A337544(A003961(n)).
 * https://oeis.org/A340194
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A337544(A003961(n)) = 2*phi(m) - m where m =
 *            A003961(A003961(n)); each prime p^e of n maps to q^e with q =
 *            nextprime(nextprime(p)); phi is multiplicative
 * Range:     i8 n <= 15, i16 n <= 127, i32 n <= 16383, i64 n <= 16383,
 *            i128 n <= 16383, big any n
 * Validated: full, pass, 16383 terms through n = 16383 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static void A340194_apply(uint64_t p, uint64_t e, seq_t *s, seq_t *t) {
    uint64_t q = next_prime(next_prime(p));
    seq_t qs = (seq_t)q;
    *s *= qs;
    *t *= (seq_t)(q - 1);
    for (uint64_t i = 1; i < e; i++) {
        *s *= qs;
        *t *= qs;
    }
}

seq_t a(idx_t n) {
    seq_t s = 1, t = 1;
    uint64_t m = (uint64_t)n;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) {
                m /= p;
                e++;
            }
            A340194_apply(p, e, &s, &t);
        }
    }
    if (m > 1) {
        A340194_apply(m, 1, &s, &t);
    }
    return 2 * t - s;
}
