/*
 * A091826  (1/p)*(1+A000254(p)-p) as p runs through the primes.
 * https://oeis.org/A091826
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1 + A000254(p) - p)/p where p = prime(n); A000254(0)=0,
 *            A000254(k) = k*A000254(k-1) + (k-1)!
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 5, u64 n <= 8, u128 n <= 11,
 *            big any n
 * Validated: full, pass, 87 terms through n = 87 (2026-11-26)
 * Helpers:   nth_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/nth_prime.h"

static seq_t A000254_a(idx_t n)
{
    seq_t r = 0;
    seq_t f = 1; /* (k-1)! */
    idx_t k;
    for (k = 1; k <= n; k++) {
        r = r * (seq_t)k + f;
        f = f * (seq_t)k;
    }
    return r;
}

seq_t a(idx_t n)
{
    idx_t p = (idx_t)nth_prime(n);
    seq_t v = A000254_a(p) + 1 - (seq_t)p;
    return v / (seq_t)p;
}
