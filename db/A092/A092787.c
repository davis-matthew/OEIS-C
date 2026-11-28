/*
 * A092787  Primes in the sequence A005349 - 1.
 * https://oeis.org/A092787
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, base
 * Formula:   a(n) = n-th prime p such that p+1 is a Niven number (divisible
 *            by its digit sum); computed by search
 * Range:     u8 n <= 35, u16 n <= 1889, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 4122
 * Validated: full, timeout, 4122 terms through n = 4122 (2026-11-26)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime_seq.h"

static seq_t A092787_digit_sum(seq_t num) {
    seq_t sum = 0;
    while (num > 0) {
        sum += num % 10;
        num /= 10;
    }
    return sum;
}

seq_t a(idx_t n) {
    idx_t count = 0;
    seq_t m = 1;
    while (count < n) {
        m++;
        seq_t q = m + 1;
        seq_t ds = A092787_digit_sum(q);
        if (q % ds == 0 && is_prime_seq(m)) {
            count++;
        }
    }
    return m;
}
