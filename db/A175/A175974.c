/*
 * A175974  Primes p such that A175933(p)=0.
 * https://oeis.org/A175974
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th prime p such that no primorial k (1,2,6,30,...) has
 *            p-k prime (A175933(p)=0); computed by search with memoization
 * Range:     u8 n <= 3, u16 n <= 45, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 45 terms through n = 45 (2026-11-21)
 * Helpers:   is_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/is_prime.h"

static uint64_t *A175974_terms = NULL;
static size_t A175974_cnt = 0;
static size_t A175974_cap = 0;
static uint64_t A175974_next = 2;  /* next candidate to test */

static bool A175974_zero(uint64_t p)
{
    uint64_t prim = 1;
    static const uint64_t pr[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};
    size_t i = 0;
    for (;;) {
        if (prim >= p) break;
        if (is_prime((idx_t)(p - prim))) return false;
        if (i >= sizeof(pr) / sizeof(pr[0])) break;
        if (prim > UINT64_MAX / pr[i]) break;
        prim *= pr[i++];
    }
    return true;
}

seq_t a(idx_t n)
{
    while (A175974_cnt < (size_t)n) {
        uint64_t p = A175974_next;
        A175974_next = (p == 2) ? 3 : p + 2;
        if (!is_prime((idx_t)p)) continue;
        if (!A175974_zero(p)) continue;
        if (A175974_cnt == A175974_cap) {
            A175974_cap = A175974_cap ? A175974_cap * 2 : 1024;
            A175974_terms = (uint64_t *)realloc(A175974_terms, A175974_cap * sizeof(uint64_t));
        }
        A175974_terms[A175974_cnt++] = p;
    }
    return (seq_t)A175974_terms[(size_t)n - 1];
}
