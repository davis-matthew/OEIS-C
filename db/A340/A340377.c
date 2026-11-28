/*
 * A340377  Numbers k such that there are no 2-digits in the ternary expansion
 *          of A048673(k).
 * https://oeis.org/A340377
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k (increasing, k odd) such that A048673(k) =
 *            (A003961(k)+1)/2 has no digit 2 in base 3; computed by
 *            incremental search with caching
 * Range:     u8 n <= 34, u16 n <= 1146, u32 n <= 20000, u64 n <= 20000,
 *            u128 n <= 20000, big any n
 * Validated: full, pass, 20000 terms through n = 20000 (2026-11-26)
 * Helpers:   factor_u64, next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/factor_u64.h"
#include "../utils/next_prime.h"

static unsigned __int128 A340377_A048673(uint64_t n)
{
    if (n == 1) return 1;
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64(n, primes, exps, &cnt);
    unsigned __int128 prod = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t np = next_prime(primes[i]);
        for (uint64_t k = 0; k < exps[i]; ++k)
            prod *= (unsigned __int128)np;
    }
    return (prod + 1) / 2;
}

static bool A340377_no2(unsigned __int128 v)
{
    while (v > 0) {
        if ((int)(v % 3) == 2) return false;
        v /= 3;
    }
    return true;
}

static uint64_t *A340377_terms = NULL;
static size_t A340377_count = 0;
static size_t A340377_cap = 0;
static uint64_t A340377_next = 1;

seq_t a(idx_t n)
{
    size_t want = (size_t)n;
    while (A340377_count < want) {
        uint64_t k = A340377_next;
        A340377_next += 2;
        if (A340377_no2(A340377_A048673(k))) {
            if (A340377_count == A340377_cap) {
                size_t nc = A340377_cap ? A340377_cap * 2 : 1024;
                A340377_terms = (uint64_t *)realloc(A340377_terms, nc * sizeof(uint64_t));
                A340377_cap = nc;
            }
            A340377_terms[A340377_count++] = k;
        }
    }
    return (seq_t)A340377_terms[want - 1];
}
