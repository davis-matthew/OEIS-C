/*
 * A387712  Primitive terms of A387711: numbers k for which A003959(k) > 2*k,
 *          but for all whose proper divisors d|k, d<k, A003959(d) <= 2*d.
 * https://oeis.org/A387712
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k with A003959(k) > 2k and A003959(d) <= 2d for all
 *            proper divisors d of k (sieve with doubling limit; A003959 is
 *            completely multiplicative, f(k)=f(k/spf)*(spf+1))
 * Range:     u8 n <= 18, u16 n <= 1490, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *prim_terms = NULL;
static size_t prim_cnt = 0;
static uint64_t prim_limit = 0;

static void prim_build(uint64_t L)
{
    uint32_t *spf = (uint32_t *)calloc((size_t)L + 1, sizeof(uint32_t));
    uint64_t *f = (uint64_t *)malloc(((size_t)L + 1) * sizeof(uint64_t));
    unsigned char *mark = (unsigned char *)calloc((size_t)L + 1, 1);
    uint64_t *out = (uint64_t *)malloc(((size_t)L / 2 + 16) * sizeof(uint64_t));
    size_t cnt = 0;
    if (!spf || !f || !mark || !out) abort();
    f[0] = 0;
    f[1] = 1;
    for (uint64_t i = 2; i <= L; ++i) {
        if (spf[i] == 0) {
            for (uint64_t j = i; j <= L; j += i)
                if (spf[j] == 0) spf[j] = (uint32_t)i;
        }
        f[i] = f[i / spf[i]] * ((uint64_t)spf[i] + 1);
    }
    for (uint64_t k = 2; k <= L; ++k) {
        if (f[k] > 2 * k) {
            if (!mark[k]) {
                out[cnt++] = k;
                for (uint64_t m = 2 * k; m <= L; m += k) mark[m] = 1;
            }
        }
    }
    free(spf);
    free(f);
    free(mark);
    free(prim_terms);
    prim_terms = out;
    prim_cnt = cnt;
    prim_limit = L;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (prim_limit == 0) prim_build(1u << 16);
    while (prim_cnt < (size_t)n) prim_build(prim_limit * 2);
    return (seq_t)prim_terms[(size_t)n - 1];
}
