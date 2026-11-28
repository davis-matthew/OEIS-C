/*
 * A347938  Primitive terms of A347935: terms of A347935 that are not
 *          multiples of other terms of A347935.
 * https://oeis.org/A347938
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th number k such that the sum of the abundant divisors
 *            of k exceeds 2k (A347935) and that is not a multiple of a
 *            smaller such number; computed by sieve with doubling limit
 * Range:     u8 n <= 5, u16 n <= 749, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static uint64_t *prim_terms = NULL;
static size_t prim_cnt = 0;
static uint64_t cur_limit = 0;

static void A347938_build(uint64_t limit)
{
    uint64_t i, j;
    uint64_t *sg = (uint64_t *)calloc(limit + 1, sizeof(uint64_t));
    uint64_t *sa = (uint64_t *)calloc(limit + 1, sizeof(uint64_t));
    unsigned char *mark = (unsigned char *)calloc(limit + 1, 1);
    if (!sg || !sa || !mark) abort();
    for (i = 1; i <= limit; ++i)
        for (j = i; j <= limit; j += i) sg[j] += i;
    for (i = 1; i <= limit; ++i)
        if (sg[i] > 2 * i)
            for (j = i; j <= limit; j += i) sa[j] += i;
    free(sg);
    free(prim_terms);
    prim_terms = (uint64_t *)malloc(sizeof(uint64_t) * (limit / 8 + 16));
    size_t cap = limit / 8 + 16;
    if (!prim_terms) abort();
    prim_cnt = 0;
    for (i = 1; i <= limit; ++i) {
        if (sa[i] > 2 * i && !mark[i]) {
            if (prim_cnt >= cap) {
                cap *= 2;
                prim_terms = (uint64_t *)realloc(prim_terms, sizeof(uint64_t) * cap);
                if (!prim_terms) abort();
            }
            prim_terms[prim_cnt++] = i;
            for (j = 2 * i; j <= limit; j += i) mark[j] = 1;
        }
    }
    free(sa);
    free(mark);
    cur_limit = limit;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t limit = cur_limit ? cur_limit : 4096;
    while (cur_limit == 0 || prim_cnt < n) {
        if (cur_limit != 0) limit = cur_limit * 2;
        A347938_build(limit);
    }
    return (seq_t)prim_terms[n - 1];
}
