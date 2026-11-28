/*
 * A164902  Those positive integers that occur at least once as a sum of any
 *          two distinct terms of sequence A164901.
 * https://oeis.org/A164902
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search/sieve. A164901 is built greedily: 1 is the first term,
 *            and each later term is the smallest m that is coprime to every
 *            sum of two distinct earlier terms (this rule is inferred from
 *            the listed terms, not from the OEIS entry). a(n) is the n-th
 *            smallest sum of two distinct terms of A164901
 * Range:     u8 n <= 68, u16 n <= 68, u32 n <= 68, u64 n <= 68, u128 n <= 68,
 *            big any n
 * Validated: partial, pass, 68 terms through n = 68 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static uint64_t *T_list = NULL;
static size_t T_cnt = 0;
static uint64_t T_limit = 0;

static void mark_factors(uint64_t x, unsigned char *forb)
{
    uint64_t p;
    for (p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            forb[p] = 1;
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1) forb[x] = 1;
}

static int has_forbidden_factor(uint64_t x, const unsigned char *forb)
{
    uint64_t p;
    for (p = 2; p * p <= x; p++) {
        if (x % p == 0) {
            if (forb[p]) return 1;
            while (x % p == 0) x /= p;
        }
    }
    if (x > 1 && forb[x]) return 1;
    return 0;
}

static void build(uint64_t L)
{
    unsigned char *forb = (unsigned char *)calloc((size_t)(2 * L + 2), 1);
    unsigned char *inT = (unsigned char *)calloc((size_t)(L + 1), 1);
    uint64_t *S = (uint64_t *)malloc(sizeof(uint64_t) * (size_t)(L + 1));
    size_t sc = 0, i;
    uint64_t m;

    for (m = 1; m <= L; m++) {
        if (m > 1 && has_forbidden_factor(m, forb)) continue;
        for (i = 0; i < sc; i++) {
            uint64_t s = m + S[i];
            mark_factors(s, forb);
            if (s <= L) inT[s] = 1;
        }
        S[sc++] = m;
    }

    free(T_list);
    T_cnt = 0;
    for (m = 1; m <= L; m++) if (inT[m]) T_cnt++;
    T_list = (uint64_t *)malloc(sizeof(uint64_t) * (T_cnt ? T_cnt : 1));
    T_cnt = 0;
    for (m = 1; m <= L; m++) if (inT[m]) T_list[T_cnt++] = m;
    T_limit = L;

    free(forb);
    free(inT);
    free(S);
}

seq_t a(idx_t n)
{
    uint64_t L = T_limit ? T_limit : 256;
    if (T_limit == 0) build(L);
    while ((uint64_t)T_cnt < (uint64_t)n) {
        L *= 2;
        build(L);
    }
    return (seq_t)T_list[n - 1];
}
