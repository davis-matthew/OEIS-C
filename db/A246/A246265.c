/*
 * A246265  Permutation of natural numbers: a(n) = (1+A048673(A246261(n)))/2.
 * https://oeis.org/A246265
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (1+A048673(A246261(n)))/2, where A048673(m) =
 *            (A003961(m)+1)/2 and A246261 lists k with A003961(k) == 1 (mod
 *            4); A246261 is found by incremental search
 * Range:     u8 n <= 26, u16 n <= 871, u32 n <= 10001, u64 n <= 10001,
 *            u128 n <= 10001, big any n
 * Validated: full, pass, 10001 terms through n = 10001 (2026-11-26)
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

static bool A246265_good(uint64_t m) {
    unsigned cnt = 0;
    for (uint64_t p = 2; p * p <= m; p++) {
        if (m % p == 0) {
            uint64_t q = next_prime(p);
            while (m % p == 0) {
                m /= p;
                if ((q & 3) == 3) cnt++;
            }
        }
    }
    if (m > 1) {
        if ((next_prime(m) & 3) == 3) cnt++;
    }
    return (cnt & 1) == 0;
}

static uint64_t *A246265_terms = NULL;
static size_t A246265_count = 0;
static size_t A246265_cap = 0;
static uint64_t A246265_next = 1;

static uint64_t A246265_A246261(idx_t n) {
    while (A246265_count < (size_t)n) {
        if (A246265_good(A246265_next)) {
            if (A246265_count == A246265_cap) {
                size_t nc = A246265_cap ? A246265_cap * 2 : 1024;
                uint64_t *t = (uint64_t *)realloc(A246265_terms, nc * sizeof(uint64_t));
                if (!t) return 0;
                A246265_terms = t;
                A246265_cap = nc;
            }
            A246265_terms[A246265_count++] = A246265_next;
        }
        A246265_next++;
    }
    return A246265_terms[n - 1];
}

static seq_t A246265_A048673(uint64_t k) {
    if (k == 1) return (seq_t)1;
    uint64_t primes[64];
    uint64_t exps[64];
    size_t cnt = 0;
    factor_u64(k, primes, exps, &cnt);
    seq_t prod = (seq_t)1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t np = next_prime(primes[i]);
        for (uint64_t j = 0; j < exps[i]; ++j)
            prod = prod * (seq_t)np;
    }
    return (prod + (seq_t)1) / (seq_t)2;
}

seq_t a(idx_t n)
{
    uint64_t k = A246265_A246261(n);
    seq_t v = A246265_A048673(k);
    return (v + (seq_t)1) / (seq_t)2;
}
