/*
 * A163507  Erroneous version of A003963.
 * https://oeis.org/A163507
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(1) = 0; for n > 1, a(n) = A003963(n): if n = Product
 *            prime(k)^e(k) then a(n) = Product k^e(k)
 * Range:     i8 n <= 86, i16 n <= 86, i32 n <= 86, i64 n <= 86, i128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static bool A163507_is_prime(uint64_t p) {
    if (p < 2) return false;
    if (p < 4) return true;
    if (p % 2 == 0 || p % 3 == 0) return false;
    for (uint64_t i = 5; i * i <= p; i += 6) {
        if (p % i == 0 || p % (i + 2) == 0) return false;
    }
    return true;
}

static uint64_t A163507_count_primes(uint64_t p) {
    if (p < 2) return 0;
    uint64_t count = 1;
    for (uint64_t i = 3; i <= p; i += 2) {
        if (A163507_is_prime(i)) count++;
    }
    return count;
}

seq_t a(idx_t n) {
    if (n == 1) return 0;
    uint64_t m = (uint64_t)n;
    seq_t result = 1;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) {
                e++;
                m /= p;
            }
            seq_t k = (seq_t)A163507_count_primes(p);
            while (e--) result *= k;
        }
    }
    if (m > 1) {
        result *= (seq_t)A163507_count_primes(m);
    }
    return result;
}
