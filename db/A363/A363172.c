/*
 * A363172  Primitive terms of A363171: terms of A363171 with no proper
 *          divisor in A363171.
 * https://oeis.org/A363172
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with k*rad(k) abundant (A363171) and no k/p (p
 *            prime, p|k) in A363171; computed by sieve search with doubling
 *            limit
 * Range:     u8 n <= 11, u16 n <= 437, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include <stdlib.h>

static uint64_t *A363172_terms = 0;
static uint64_t A363172_cnt = 0;
static uint64_t A363172_limit = 0;

static void A363172_build(uint64_t L)
{
    uint32_t *spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    unsigned char *good = (unsigned char *)calloc(L + 1, 1);
    uint64_t i, j;
    for (i = 2; i <= L; i++) {
        if (spf[i] == 0) {
            for (j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
    }
    for (i = 1; i <= L; i++) {
        unsigned __int128 sig = 1, m = 1;
        uint64_t t = i;
        while (t > 1) {
            uint64_t p = spf[t];
            unsigned __int128 pw = 1, s = 1;
            while (t % p == 0) {
                t /= p;
                pw *= p;
                s += pw;
            }
            pw *= p;
            s += pw;
            sig *= s;
            m *= pw;
        }
        good[i] = (sig > 2 * m) ? 1 : 0;
    }
    free(A363172_terms);
    A363172_terms = (uint64_t *)malloc((L / 4 + 16) * sizeof(uint64_t));
    A363172_cnt = 0;
    for (i = 2; i <= L; i++) {
        if (!good[i]) continue;
        bool prim = true;
        uint64_t t = i;
        while (t > 1) {
            uint64_t p = spf[t];
            while (t % p == 0) t /= p;
            if (good[i / p]) { prim = false; break; }
        }
        if (prim) A363172_terms[A363172_cnt++] = i;
    }
    A363172_limit = L;
    free(spf);
    free(good);
}

seq_t a(idx_t n)
{
    if (A363172_limit == 0) A363172_build(1u << 16);
    while (A363172_cnt < (uint64_t)n)
        A363172_build(A363172_limit * 2);
    return (seq_t)A363172_terms[n - 1];
}
