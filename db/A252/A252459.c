/*
 * A252459  a(n) = Number of iterations of A003961 starting from n which are
 *          needed before the result is one of the numbers in A251726. a(1) =
 *          0 by convention.
 * https://oeis.org/A252459
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 0 if n=1 or gpf(n) < spf(n)^2; otherwise a(n) = 1 +
 *            a(A003961(n)). Computed by stepping (spf, gpf) to the next
 *            primes until gpf < spf^2
 * Range:     u8 n <= 10001, u16 n <= 10001, u32 n <= 10001, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10001 terms through n = 10001 (2026-11-26)
 * Helpers:   largest_prime_factor, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/largest_prime_factor.h"
#include "../utils/next_prime.h"

static uint64_t A252459_spf(uint64_t n)
{
    if (n % 2 == 0) return 2;
    for (uint64_t i = 3; i <= n / i; i += 2)
        if (n % i == 0) return i;
    return n;
}

seq_t a(idx_t n)
{
    if (n <= 1) return (seq_t)0;
    uint64_t m = (uint64_t)n;
    uint64_t p = A252459_spf(m);
    uint64_t q = largest_prime_factor(m);
    uint64_t k = 0;
    while (p <= UINT32_MAX && q >= p * p) {
        p = next_prime(p);
        q = next_prime(q);
        k++;
    }
    return (seq_t)k;
}
