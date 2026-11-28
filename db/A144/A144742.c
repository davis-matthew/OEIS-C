/*
 * A144742  Integers m such that phi(2, m) = A144740(m) > phi(2, k) for 0 < k
 *          < m.
 * https://oeis.org/A144742
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  easy, nonn, changed
 * Formula:   a(n) = n-th prime p such that the number of semiprimes < p
 *            exceeds that of all earlier primes (found by a sieve with a
 *            running semiprime count, doubling the limit as needed)
 * Range:     u8 n <= 35, u16 n <= 4812, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A144742_terms = NULL;
static size_t A144742_cnt = 0;
static uint64_t A144742_limit = 0;

static void A144742_build(uint64_t L)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint64_t *out = (uint64_t *)malloc(sizeof(uint64_t) * ((size_t)L / 2 + 2));
    uint64_t i, j, S = 0, best = 0;
    size_t c = 0;
    if (!spf || !out) {
        free(spf);
        free(out);
        return;
    }
    for (i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= L; j += i)
                if (spf[j] == 0)
                    spf[j] = (uint32_t)i;
        }
    }
    for (i = 2; i <= L; i++) {
        if (spf[i] == i) {
            if (S > best) {
                best = S;
                out[c++] = i;
            }
        } else {
            uint64_t r = i / spf[i];
            if (spf[r] == r)
                S++;
        }
    }
    free(spf);
    free(A144742_terms);
    A144742_terms = out;
    A144742_cnt = c;
    A144742_limit = L;
}

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    while ((idx_t)A144742_cnt < n) {
        uint64_t L = A144742_limit < 4096 ? 4096 : A144742_limit * 2;
        A144742_build(L);
        if (A144742_limit < L)
            return (seq_t)0;
    }
    return (seq_t)A144742_terms[n - 1];
}
