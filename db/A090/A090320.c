/*
 * A090320  Duplicate of A085909.
 * https://oeis.org/A090320
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  dead
 * Formula:   a(n) = smallest prime p > prime(n) such that p + prime(n+1) -
 *            prime(n) is the next prime after p; a(1) = 0 (search over
 *            primes)
 * Range:     i8 n <= 22, i16 n <= 23, i32 n <= 23, i64 n <= 23, i128 n <= 23,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 23 (2026-11-21)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/next_prime.h"

static uint32_t A085909_get_prime(idx_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz   = 0;
    static size_t cap  = 0;
    static uint32_t cand = 3;

    if (cap == 0) {
        cap = 8;
        pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
        if (!pr) abort();
        sz = 0;
    }

    while (sz < (size_t)k) {
        if (sz == 0) {
            pr[sz++] = 2;
            continue;
        }
        uint32_t p = cand;
        bool ok = true;
        for (size_t i = 0; i < sz; ++i) {
            uint32_t prime = pr[i];
            if ((uint64_t)prime * prime > (uint64_t)p) break;
            if (p % prime == 0) { ok = false; break; }
        }
        if (!ok) {
            cand += 2;
            continue;
        }
        if (sz == cap) {
            cap <<= 1;
            pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
            if (!pr) abort();
        }
        pr[sz++] = p;
        cand = p + 2;
    }

    return pr[(size_t)k - 1];
}

static seq_t A085909_a(idx_t n)
{
    if (n == 1) return (seq_t)0;

    uint32_t p_n   = A085909_get_prime(n);
    uint32_t p_np1 = A085909_get_prime(n + 1);
    uint32_t diff = p_np1 - p_n;

    uint64_t p = next_prime((uint64_t)p_n + 1);

    for (;;)
    {
        uint64_t q = next_prime(p + 1);
        if ((uint32_t)(q - p) == diff)
            return (seq_t)p;
        p = q;
    }
}

seq_t a(idx_t n)
{
    return A085909_a(n);
}
