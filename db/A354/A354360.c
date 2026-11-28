/*
 * A354360  Positions of 1's in A354366.
 * https://oeis.org/A354360
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A354366(k) = 1, i.e. k is not
 *            squarefree, or k is squarefree and prod over odd primes p|k of
 *            prevprime(p) divides k. Computed by a linear scan over k
 * Range:     u8 n <= 73, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   factor_u64, is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/is_prime.h"

static uint64_t A354360_prev_prime(uint64_t p)
{
    uint64_t q = p - 1;
    while (q > 2 && !is_prime((idx_t)q)) --q;
    return q;
}

static bool A354360_is_one(uint64_t k)
{
    if (k == 1) return true;
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    factor_u64(k, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i)
        if (ex[i] > 1) return true;
    for (size_t i = 0; i < cnt; ++i) {
        if (pr[i] == 2) continue;
        uint64_t q = A354360_prev_prime(pr[i]);
        if (k % q != 0) return false;
    }
    return true;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t k = 0;
    while (count < (uint64_t)n) {
        ++k;
        if (A354360_is_one(k)) ++count;
    }
    return (seq_t)k;
}
