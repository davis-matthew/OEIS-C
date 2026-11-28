/*
 * A341350  Numbers k for which A254049(k) [= A048673(2k-1)] is a multiple of
 *          3.
 * https://oeis.org/A341350
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with 3 | A254049(k), A254049(k) =
 *            (A003961(2k-1)+1)/2; computed by a sieve-like scan testing
 *            A003961(2k-1) == 2 (mod 3)
 * Range:     u8 n <= 130, u16 n <= 16399, u32 n <= 16399, u64 n <= 16399,
 *            u128 n <= 16399, big any n
 * Validated: full, pass, 16399 terms through n = 16399 (2026-11-26)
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

static bool A341350_test(uint64_t k)
{
    uint64_t m = 2 * k - 1;
    uint64_t pr[64];
    uint64_t ex[64];
    size_t cnt = 0;
    unsigned r = 1;
    if (m > 1) {
        factor_u64(m, pr, ex, &cnt);
        for (size_t i = 0; i < cnt; ++i) {
            unsigned np = (unsigned)(next_prime(pr[i]) % 3);
            for (uint64_t e = 0; e < ex[i]; ++e)
                r = (r * np) % 3;
        }
    }
    /* (P+1)/2 divisible by 3 <=> P+1 = 0 mod 6 <=> P = 2 mod 3 (P odd) */
    return r == 2;
}

seq_t a(idx_t n)
{
    static uint64_t *terms = NULL;
    static size_t sz = 0, cap = 0;
    static uint64_t next_k = 1;

    while (sz < (size_t)n) {
        if (A341350_test(next_k)) {
            if (sz == cap) {
                cap = cap ? cap * 2 : 1024;
                terms = (uint64_t *)realloc(terms, cap * sizeof(uint64_t));
                if (!terms) abort();
            }
            terms[sz++] = next_k;
        }
        ++next_k;
    }
    return (seq_t)terms[(size_t)n - 1];
}
