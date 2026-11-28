/*
 * A292204  Primes as they appear in A006068.
 * https://oeis.org/A292204
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th prime among A006068(k) for k = 1, 2, 3, ...,
 *            where A006068(k) = k XOR [k/2] XOR [k/4] XOR
 * Range:     u8 n <= 54, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/is_prime.h"

static idx_t A006068_a_idx(idx_t n)
{
    idx_t result = n;
    idx_t shifted = n;

    while (shifted > 0) {
        shifted >>= 1;
        result ^= shifted;
    }

    return result;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k;
    if (n < 1)
        return (seq_t)0;
    for (k = 1;; k++) {
        idx_t v = A006068_a_idx(k);
        if (v >= 2 && is_prime(v)) {
            count++;
            if (count == n)
                return (seq_t)v;
        }
    }
}
