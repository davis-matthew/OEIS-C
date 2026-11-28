/*
 * A245448  Permutation of natural numbers: a(n) = A064216(A064216(n)).
 * https://oeis.org/A245448
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A064216(A064216(n)), where A064216(n) replaces each prime
 *            p in 2n-1 by prevprime(p)
 * Range:     u8 n <= 74, u16 n <= 10001, u32 n <= 10001, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10001 terms through n = 10001 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A245448_isprime(uint64_t x)
{
    if (x < 2) return 0;
    if (x < 4) return 1;
    if ((x & 1) == 0) return 0;
    for (uint64_t d = 3; d <= x / d; d += 2)
        if (x % d == 0) return 0;
    return 1;
}

static uint64_t A245448_prevprime(uint64_t p)
{
    for (uint64_t q = p - 1; q >= 2; --q)
        if (A245448_isprime(q)) return q;
    return 2;
}

static uint64_t A245448_A064216(uint64_t n)
{
    uint64_t t = 2ULL * n - 1ULL;
    uint64_t result = 1;
    uint64_t temp = t;
    for (uint64_t p = 3; p <= temp / p; p += 2) {
        if (temp % p == 0) {
            uint64_t prev = A245448_prevprime(p);
            while (temp % p == 0) {
                temp /= p;
                result *= prev;
            }
        }
    }
    if (temp > 1ULL)
        result *= A245448_prevprime(temp);
    return result;
}

seq_t a(idx_t n)
{
    uint64_t m = A245448_A064216((uint64_t)n);
    return (seq_t)A245448_A064216(m);
}
