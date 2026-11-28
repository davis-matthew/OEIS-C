/*
 * A383687  Disjunctive union of A383685 and A383686.
 * https://oeis.org/A383687
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = n-th prime p_k with Q(k) xor Q(k-1), where Q(k) means
 *            p_{k+1}-p_k = dr(p_{k+1})-dr(p_k) (dr = digital root), Q(0) =
 *            false. Computed by a search over consecutive primes
 * Range:     u8 n <= 40, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/next_prime.h"

static uint64_t A383687_dr(uint64_t x)
{
    return x == 0 ? 0 : 1 + (x - 1) % 9;
}

seq_t a(idx_t n)
{
    static uint64_t *cache = NULL;
    static size_t len = 0, cap = 0;
    static uint64_t p = 2;          /* current prime p_k */
    static bool prevQ = false;      /* Q(k-1) */

    if (n == 0) return (seq_t)0;

    while (len < (size_t)n) {
        uint64_t q = next_prime(p);
        bool Q = (q - p <= 8) && (A383687_dr(q) >= A383687_dr(p)) &&
                 (A383687_dr(q) - A383687_dr(p) == q - p);
        if (Q != prevQ) {
            if (len == cap) {
                cap = cap ? cap * 2 : 64;
                cache = (uint64_t *)realloc(cache, cap * sizeof(uint64_t));
                if (!cache) abort();
            }
            cache[len++] = p;
        }
        prevQ = Q;
        p = q;
    }
    return (seq_t)cache[n - 1];
}
