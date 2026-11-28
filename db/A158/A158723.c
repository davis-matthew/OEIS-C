/*
 * A158723  Greater of twin primes in A158720.
 * https://oeis.org/A158723
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p with p-2 prime and floor(p/3)+p prime
 *            (incremental search)
 * Range:     u8 n <= 5, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   is_prime_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_seq.h"

seq_t a(idx_t n)
{
    if (n == 0) return 0;

    seq_t candidate = 5;
    idx_t count = 0;

    while (1) {
        if (is_prime_seq(candidate) && is_prime_seq(candidate - 2)) {
            seq_t q = candidate + candidate / 3;
            if (is_prime_seq(q)) {
                ++count;
                if (count == n)
                    return candidate;
            }
        }
        candidate += 1;
    }
}
