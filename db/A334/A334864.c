/*
 * A334864  a(n) = A064097(A003961(n)) - A064097(n).
 * https://oeis.org/A334864
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, less
 * Formula:   a(n) = A064097(A003961(n)) - A064097(n); completely additive:
 *            a(1) = 0, a(prime(k)) = A064097(prime(k+1)) - A064097(prime(k)),
 *            where A064097(1) = 0 and A064097(p) = 1 + A064097(p-1) for prime
 *            p, and A064097 is completely additive
 * Range:     i8 n <= 65537, i16 n <= 65537, i32 n <= 65537, i64 n <= 65537,
 *            i128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static uint64_t A064097_f(uint64_t m);

static uint64_t A064097_fp(uint64_t p) {
    return 1 + A064097_f(p - 1);
}

static uint64_t A064097_f(uint64_t m) {
    uint64_t res = 0;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            res += e * A064097_fp(p);
        }
    }
    if (m > 1) res += A064097_fp(m);
    return res;
}

static seq_t A334864_pd(uint64_t p) {
    return (seq_t)A064097_fp(next_prime(p)) - (seq_t)A064097_fp(p);
}

seq_t a(idx_t n) {
    uint64_t m = (uint64_t)n;
    seq_t res = 0;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) { m /= p; e++; }
            res += (seq_t)e * A334864_pd(p);
        }
    }
    if (m > 1) res += A334864_pd(m);
    return res;
}
