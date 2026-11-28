/*
 * A307634  RUNS transform of bisection {A307720(2k): k>=1}.
 * https://oeis.org/A307634
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of the n-th run of equal values in b(k) =
 *            A307720(2k), k >= 1. A307720 is generated greedily: each new
 *            term is the smallest x for which the count of adjacent pairs
 *            with product prev*x is still below prev*x. Terms are streamed,
 *            not stored. For each prev value p, a pointer remembers t...
 * Range:     u8 n <= 30, u16 n <= 6109, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* cnt[k] = number of adjacent pairs so far with product k */
static uint32_t *A307634_cnt = NULL;
static size_t A307634_cntcap = 0;

/* ptr[p] = smallest x such that the product p*x might still be unfilled */
static uint32_t *A307634_ptr = NULL;
static size_t A307634_ptrcap = 0;

static uint64_t A307634_prev = 1;   /* last generated term of A307720 */
static uint64_t A307634_t = 1;      /* its index (a(1) = 1 already generated) */

static void A307634_grow_cnt(size_t need)
{
    size_t ncap = A307634_cntcap ? A307634_cntcap : 1024;
    while (ncap <= need) ncap <<= 1;
    A307634_cnt = (uint32_t *)realloc(A307634_cnt, ncap * sizeof(uint32_t));
    memset(A307634_cnt + A307634_cntcap, 0, (ncap - A307634_cntcap) * sizeof(uint32_t));
    A307634_cntcap = ncap;
}

static void A307634_grow_ptr(size_t need)
{
    size_t ncap = A307634_ptrcap ? A307634_ptrcap : 256;
    while (ncap <= need) ncap <<= 1;
    A307634_ptr = (uint32_t *)realloc(A307634_ptr, ncap * sizeof(uint32_t));
    for (size_t i = A307634_ptrcap; i < ncap; i++) A307634_ptr[i] = 1;
    A307634_ptrcap = ncap;
}

static uint64_t A307634_next_term(void)
{
    uint64_t p = A307634_prev;
    if ((size_t)p >= A307634_ptrcap) A307634_grow_ptr((size_t)p);
    uint64_t x = A307634_ptr[p];
    for (;;) {
        uint64_t pr = p * x;
        if ((size_t)pr >= A307634_cntcap) A307634_grow_cnt((size_t)pr);
        if ((uint64_t)A307634_cnt[pr] < pr) break;
        x++;
    }
    A307634_ptr[p] = (uint32_t)x;
    A307634_cnt[p * x]++;
    A307634_prev = x;
    A307634_t++;
    return x;
}

/* ---- runs of the bisection ---- */
static uint64_t *A307634_runs = NULL;
static size_t A307634_nruns = 0, A307634_rcap = 0;
static uint64_t A307634_cur = 0;
static uint64_t A307634_curlen = 0;

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    while (A307634_nruns < (size_t)n) {
        uint64_t v;
        do {
            v = A307634_next_term();
        } while (A307634_t & 1);          /* keep only even-indexed terms */
        if (A307634_curlen == 0) {
            A307634_cur = v;
            A307634_curlen = 1;
        } else if (v == A307634_cur) {
            A307634_curlen++;
        } else {
            if (A307634_nruns >= A307634_rcap) {
                A307634_rcap = A307634_rcap ? A307634_rcap << 1 : 1024;
                A307634_runs = (uint64_t *)realloc(A307634_runs, A307634_rcap * sizeof(uint64_t));
            }
            A307634_runs[A307634_nruns++] = A307634_curlen;
            A307634_cur = v;
            A307634_curlen = 1;
        }
    }
    return (seq_t)A307634_runs[(size_t)n - 1];
}
