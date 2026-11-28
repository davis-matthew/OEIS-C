/*
 * A339424  Composite numbers k such that A339423(k) divides k.
 * https://oeis.org/A339424
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th composite k such that A339423(k) divides k; found by
 *            a linear search over k with trial-division factorization
 * Range:     u8 n <= 87, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A339424_f(uint64_t k)
{
    uint64_t x = k, prod = 1, sum = 0;
    for (uint64_t p = 2; p * p <= x; p++) {
        while (x % p == 0) {
            prod *= p;
            x /= p;
            sum += prod;
        }
    }
    if (x > 1)
        prod *= x;          /* last prime factor: full product not added */
    else
        sum -= k;           /* last added term was the full product */
    return sum;             /* 0 for primes */
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 3;
    while (count < (uint64_t)n) {
        k++;
        uint64_t s = A339424_f(k);
        if (s > 0 && k % s == 0)
            count++;
    }
    return (seq_t)k;
}
