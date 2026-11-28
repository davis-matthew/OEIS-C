/*
 * A276127  a(n) = p_1 + p_2 + ... + p_k, where p_1*p_2*...*p_k is the prime
 *          factorization of A064413(n).
 * https://oeis.org/A276127
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(1) = 1; a(n) = A001414(A064413(n)) for n > 1, where A064413 is
 *            the EKG sequence computed iteratively and A001414 is the sum of
 *            prime factors with repetition
 * Range:     u8 n <= 485, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint32_t *ekg_terms = NULL;
static size_t ekg_len = 0;
static size_t ekg_cap = 0;

static void ekg_build(size_t cap)
{
    size_t limit = 4 * cap + 100;
    uint32_t *terms = (uint32_t *)malloc((cap + 2) * sizeof(uint32_t));
    unsigned char *used = (unsigned char *)calloc(limit + 2, 1);
    uint32_t *ptr = (uint32_t *)calloc(limit + 2, sizeof(uint32_t));
    if (!terms || !used || !ptr) exit(1);
    terms[1] = 1;
    terms[2] = 2;
    used[1] = used[2] = 1;
    for (size_t i = 3; i <= cap; i++) {
        uint32_t x = terms[i - 1];
        uint32_t best = UINT32_MAX;
        for (uint32_t p = 2; (uint64_t)p * p <= x || x > 1; p++) {
            if (x % p) {
                if ((uint64_t)p * p > x) p = x - 1; /* remaining x is prime */
                continue;
            }
            while (x % p == 0) x /= p;
            uint32_t c = ptr[p] ? ptr[p] : p;
            while (c <= limit && used[c]) c += p;
            ptr[p] = c;
            if (c < best) best = c;
        }
        used[best] = 1;
        terms[i] = best;
    }
    free(used);
    free(ptr);
    free(ekg_terms);
    ekg_terms = terms;
    ekg_len = cap;
    ekg_cap = cap;
}

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;
    if ((size_t)n > ekg_len) {
        size_t cap = (size_t)n;
        if (cap < 2 * ekg_cap) cap = 2 * ekg_cap;
        if (cap < 1024) cap = 1024;
        ekg_build(cap);
    }
    uint32_t v = ekg_terms[n];
    seq_t s = 0;
    for (uint32_t p = 2; (uint64_t)p * p <= v; p++) {
        while (v % p == 0) {
            s += p;
            v /= p;
        }
    }
    if (v > 1) s += v;
    return s;
}
