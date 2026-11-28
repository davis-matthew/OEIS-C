/*
 * A103790  a(n) = the minimum k that makes prime(n)+A019565(k) prime.
 * https://oeis.org/A103790
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = least k >= 0 such that prime(n) + A019565(k) is prime;
 *            found by search, where A019565(k) = Product_{j in bits of k}
 *            prime(j+1)
 * Range:     u8 n <= 53, u16 n <= 103, u32 n <= 103, u64 n <= 103,
 *            u128 n <= 103, big any n
 * Validated: partial, pass, 103 terms through n = 103 (2026-11-21)
 * Helpers:   is_prime_seq, nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/nth_prime.h"
#include "../utils/is_prime_seq.h"

static const uint32_t A103790_primes[64] = {
    2, 3, 5, 7, 11, 13, 17, 19,
    23, 29, 31, 37, 41, 43, 47, 53,
    59, 61, 67, 71, 73, 79, 83, 89,
    97, 101, 103, 107, 109, 113, 127, 131,
    137, 139, 149, 151, 157, 163, 167, 173,
    179, 181, 191, 193, 197, 199, 211, 223,
    227, 229, 233, 239, 241, 251, 257, 263,
    269, 271, 277, 281, 283, 293, 307, 311
};

static seq_t A103790_A019565(idx_t n)
{
    seq_t result = 1;
    unsigned bit = 0;
    while (n != 0) {
        if (n & 1ULL) {
            result *= (seq_t)A103790_primes[bit];
        }
        n >>= 1;
        ++bit;
    }
    return result;
}

seq_t a(idx_t n)
{
    seq_t p = (seq_t)nth_prime(n);
    idx_t k = 0;
    for (;; ++k) {
        seq_t v = p + A103790_A019565(k);
        if (is_prime_seq(v)) {
            return (seq_t)k;
        }
    }
}
