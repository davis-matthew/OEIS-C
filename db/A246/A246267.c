/*
 * A246267  Permutation of natural numbers: a(n) = A048673(A246263(n))/2.
 * https://oeis.org/A246267
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A048673(A246263(n))/2 = (A003961(m)+1)/4, where m is the
 *            n-th number with A003961(m) == 3 (mod 4); found by search
 * Range:     u8 n <= 24, u16 n <= 758, u32 n <= 10001, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10001 terms through n = 10001 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static bool A246267_ok(uint64_t m) {
    uint64_t r = 1;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p) & 3;
            while (m % p == 0) {
                m /= p;
                r = (r * q) & 3;
            }
        }
    }
    if (m > 1) {
        r = (r * (next_prime(m) & 3)) & 3;
    }
    return r == 3;
}

static seq_t A246267_shift(uint64_t m) {
    seq_t prod = 1;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            seq_t q = (seq_t)next_prime(p);
            while (m % p == 0) {
                m /= p;
                prod = prod * q;
            }
        }
    }
    if (m > 1) {
        prod = prod * (seq_t)next_prime(m);
    }
    return prod;
}

seq_t a(idx_t n) {
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A246267_ok(m)) count++;
    }
    return (A246267_shift(m) + 1) / 4;
}
