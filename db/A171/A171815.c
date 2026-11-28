/*
 * A171815  Values of A171743 that are 1 less than a prime, listed in the
 *          order in which they appear.
 * https://oeis.org/A171815
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn
 * Formula:   search: a(n) = n-th value of A171743(k) = phi(prime(k) +
 *            prime(k+1)), k = 1, 2, ..., for which A171743(k) + 1 is prime
 *            (repeats kept)
 * Range:     u8 n <= 23, u16 n <= 57, u32 n <= 57, u64 n <= 57, u128 n <= 57,
 *            big any n
 * Validated: partial, pass, 57 terms through n = 57 (2026-11-21)
 * Helpers:   is_prime_u64, totient_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/totient_u64.h"
#include "../utils/is_prime_u64.h"

static uint32_t A171815_get_prime(idx_t k)
{
    static uint32_t *pr = NULL;
    static size_t sz   = 0;
    static size_t cap  = 0;
    static uint32_t cand = 3;

    if (cap == 0) {
        cap = 8;
        pr = (uint32_t *)realloc(pr, cap * sizeof(uint32_t));
        if (!pr) abort();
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

/* A171743(k) = phi(prime(k) + prime(k+1)), computed natively */
static uint64_t A171743_a_u64(idx_t k)
{
    uint64_t p1 = A171815_get_prime(k);
    uint64_t p2 = A171815_get_prime(k + 1);
    return totient_u64(p1 + p2);
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t k = 1;
    for (;;) {
        uint64_t v = A171743_a_u64(k);
        if (is_prime_u64(v + 1)) {
            count++;
            if (count == n)
                return (seq_t)v;
        }
        k++;
    }
}
