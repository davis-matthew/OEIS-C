/*
 * A134677  Records in A069360.
 * https://oeis.org/A134677
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record (strict new maximum, starting with 0) of
 *            A069360(m) = #{primes p<q : p+q = 4m}, found by sieve + search
 * Range:     u8 n <= 34, u16 n <= 107, u32 n <= 107, u64 n <= 107,
 *            u128 n <= 107, big any n
 * Validated: full, pass, 107 terms through n = 107 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static uint64_t *A134677_rec = 0;
static size_t A134677_cnt = 0;
static size_t A134677_cap = 0;
static uint64_t A134677_N = 0;

static void A134677_push(uint64_t v)
{
    if (A134677_cnt == A134677_cap) {
        size_t nc = A134677_cap ? A134677_cap * 2 : 256;
        uint64_t *np = (uint64_t *)realloc(A134677_rec, nc * sizeof(uint64_t));
        A134677_rec = np;
        A134677_cap = nc;
    }
    A134677_rec[A134677_cnt++] = v;
}

static void A134677_compute(uint64_t N)
{
    uint64_t L = 4 * N + 1;
    unsigned char *comp = (unsigned char *)calloc((size_t)L + 1, 1);
    uint32_t *pr = (uint32_t *)malloc(sizeof(uint32_t) * ((size_t)L / 2 + 16));
    size_t np = 0;
    comp[0] = comp[1] = 1;
    for (uint64_t i = 2; i <= L; i++) {
        if (!comp[i]) {
            pr[np++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= L; j += i) comp[j] = 1;
        }
    }
    A134677_cnt = 0;
    A134677_push(0);
    uint64_t best = 0;
    for (uint64_t n = 1; n <= N; n++) {
        uint64_t m = 4 * n, lim = 2 * n, c = 0;
        for (size_t i = 1; i < np; i++) {   /* skip 2 */
            uint64_t p = pr[i];
            if (p >= lim) break;
            if (!comp[m - p]) c++;
        }
        if (c > best) {
            best = c;
            A134677_push(c);
        }
    }
    A134677_N = N;
    free(comp);
    free(pr);
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A134677_N == 0) A134677_compute(1024);
    while ((uint64_t)A134677_cnt < (uint64_t)n)
        A134677_compute(A134677_N * 2);
    return (seq_t)A134677_rec[n - 1];
}
