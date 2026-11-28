/*
 * A177343  Number of times the n-th prime occurs in A039654.
 * https://oeis.org/A177343
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + #{ k < prime(n) : A039654(k) = prime(n) }; computed
 *            by a sieve of sigma and direct iteration of x -> sigma(x)-1
 *            (strictly increasing for composite x, so stop once x >=
 *            prime(n))
 * Range:     u8 n <= 1229, u16 n <= 1229, u32 n <= 1229, u64 n <= 1229,
 *            u128 n <= 1229, big any n
 * Validated: full, pass, 1229 terms through n = 1229 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/is_prime_u64.h"

seq_t a(idx_t n)
{
    /* find p = n-th prime */
    uint64_t p = 1;
    uint64_t cnt = 0;
    while (cnt < (uint64_t)n) {
        p++;
        if (is_prime_u64(p)) cnt++;
    }

    size_t sz = (size_t)p + 1;
    uint64_t *sig = (uint64_t *)calloc(sz, sizeof(uint64_t));
    if (!sig) return (seq_t)1;
    for (uint64_t d = 1; d <= p; d++)
        for (uint64_t m = d; m <= p; m += d)
            sig[m] += d;

    uint64_t count = 1;
    for (uint64_t k = 2; k < p; k++) {
        uint64_t x = k;
        while (x < p) {
            if (is_prime_u64(x)) break;
            x = sig[x] - 1;
        }
        if (x == p) count++;
    }
    free(sig);
    return (seq_t)count;
}
