/*
 * A337549  a(n) = A003972(n) - n.
 * https://oeis.org/A337549
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A003972(n) - n, where A003972 is multiplicative with
 *            a(p^e) = (q-1)*q^(e-1), q = nextPrime(p)
 * Range:     u8 n <= 63, u16 n <= 2047, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_u64.h"

static uint64_t A003972_next_prime(uint64_t p) {
    if (p == 2) return 3;
    uint64_t q = p + 2;
    while (!is_prime_u64(q)) {
        q += 2;
    }
    return q;
}

static seq_t A003972_a(idx_t n) {
    if (n == 1) return 1;

    seq_t result = 1;
    uint64_t m = (uint64_t)n;

    if (m % 2 == 0) {
        uint64_t e = 0;
        while (m % 2 == 0) {
            e++;
            m /= 2;
        }
        seq_t term = 2;
        for (uint64_t i = 1; i < e; i++) {
            term *= 3;
        }
        result *= term;
    }

    for (uint64_t p = 3; p * p <= m; p += 2) {
        if (m % p == 0) {
            uint64_t e = 0;
            while (m % p == 0) {
                e++;
                m /= p;
            }

            uint64_t q = A003972_next_prime(p);
            seq_t term = (seq_t)(q - 1);
            for (uint64_t i = 1; i < e; i++) {
                term *= (seq_t)q;
            }
            result *= term;
        }
    }

    if (m > 1) {
        uint64_t q = A003972_next_prime(m);
        result *= (seq_t)(q - 1);
    }

    return result;
}

seq_t a(idx_t n) {
    return A003972_a(n) - (seq_t)n;
}
