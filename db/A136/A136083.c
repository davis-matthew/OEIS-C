/*
 * A136083  Son primes of order 6.
 * https://oeis.org/A136083
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime q such that 13*q + 12 is also prime (search)
 * Range:     u8 n <= 3, u16 n <= 201, u32 n <= 7261, u64 n <= 7367,
 *            u128 n <= 7342, big n <= 5901
 * Validated: full, timeout, 5901 terms through n = 5901 (2026-11-26)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"

seq_t a(idx_t n) {
    if (n == 0) return 0;
    idx_t count = 0;
    seq_t q = 3;
    for (;; q += 2) {
        if (!is_prime_seq(q)) continue;
        seq_t p = q * 13 + 12;
        if (is_prime_seq(p)) {
            count++;
            if (count == n) return q;
        }
    }
}
