/*
 * A143245  Primes in A098957.
 * https://oeis.org/A143245
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, look, base
 * Formula:   a(n) = n-th prime among the terms of A098957 (bit-reversal of
 *            prime(k)); computed by scanning primes in order and testing each
 *            reversal for primality
 * Range:     u8 n <= 38, u16 n <= 2247, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/is_prime_u64.h"

static uint64_t *A143245_terms = NULL;
static size_t A143245_cnt = 0;
static size_t A143245_cap = 0;
static uint64_t A143245_next = 2;

static uint64_t A143245_rev(uint64_t p)
{
    uint64_t r = 0;
    while (p) {
        r = (r << 1) | (p & 1);
        p >>= 1;
    }
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0)
        return 0;
    while (A143245_cnt < (size_t)n) {
        uint64_t p = A143245_next;
        A143245_next = (p == 2) ? 3 : p + 2;
        if (!is_prime_u64(p))
            continue;
        uint64_t r = A143245_rev(p);
        if (!is_prime_u64(r))
            continue;
        if (A143245_cnt == A143245_cap) {
            size_t nc = A143245_cap ? A143245_cap * 2 : 1024;
            uint64_t *t = (uint64_t *)realloc(A143245_terms, nc * sizeof(uint64_t));
            if (!t)
                return 0;
            A143245_terms = t;
            A143245_cap = nc;
        }
        A143245_terms[A143245_cnt++] = r;
    }
    return (seq_t)A143245_terms[n - 1];
}
