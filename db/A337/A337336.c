/*
 * A337336  a(n) = A048673(n^2).
 * https://oeis.org/A337336
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1 + A003961(n)^2)/2 = A048673(n^2), where A003961 shifts
 *            each prime factor of n to the next prime
 * Range:     u8 n <= 7, u16 n <= 47, u32 n <= 1535, u64 n <= 8191,
 *            u128 n <= 8191, big any n
 * Validated: full, pass, 8191 terms through n = 8191 (2026-11-26)
 * Helpers:   factor_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"

seq_t a(idx_t n)
{
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    seq_t prod = (seq_t)1;

    if (n > 1)
        factor_u64((uint64_t)n, primes, exps, &cnt);

    for (size_t i = 0; i < cnt; ++i) {
        seq_t np = (seq_t)next_prime(primes[i]);
        for (uint64_t k = 0; k < exps[i]; ++k)
            prod = prod * np;
    }

    /* (prod^2 + 1) / 2, with prod odd or even handled by exact integer division */
    return (prod * prod + (seq_t)1) / (seq_t)2;
}
