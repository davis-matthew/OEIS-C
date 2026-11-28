/*
 * A358423  Numbers k such that A030717(k) = 5.
 * https://oeis.org/A358423
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search -- generate A030717 (first list, starting from [1]; at
 *            each stage append the frequencies of the distinct values in
 *            ascending order of value) and return the n-th position k where
 *            A030717(k) = 5
 * Range:     u8 n <= 13, u16 n <= 580, u32 n <= 8044, u64 n <= 8044,
 *            u128 n <= 8044, big any n
 * Validated: full, pass, 8044 terms through n = 8044 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

/* All values of A030717 are frequencies, so they never exceed the current
   length of the list and fit in native uint64_t. The generator below keeps
   only a frequency table indexed by value, not the list itself. */

static uint64_t *A358423_cnt = NULL;   /* cnt[v] = occurrences of v so far */
static size_t    A358423_cntcap = 0;
static uint64_t  A358423_maxv = 0;     /* largest value present */
static uint64_t  A358423_len = 0;      /* terms of A030717 generated so far */
static uint64_t *A358423_buf = NULL;   /* snapshot of one stage */
static size_t    A358423_bufcap = 0;
static uint64_t *A358423_found = NULL; /* positions k with A030717(k) = 5 */
static size_t    A358423_fcnt = 0, A358423_fcap = 0;

static void A358423_ensure_cnt(uint64_t v)
{
    if ((size_t)v < A358423_cntcap) return;
    size_t nc = A358423_cntcap ? A358423_cntcap : 1024;
    while (nc <= (size_t)v) nc <<= 1;
    A358423_cnt = (uint64_t *)realloc(A358423_cnt, nc * sizeof(uint64_t));
    for (size_t i = A358423_cntcap; i < nc; ++i) A358423_cnt[i] = 0;
    A358423_cntcap = nc;
}

static void A358423_record(uint64_t k)
{
    if (A358423_fcnt >= A358423_fcap) {
        size_t nc = A358423_fcap ? A358423_fcap * 2 : 1024;
        A358423_found = (uint64_t *)realloc(A358423_found, nc * sizeof(uint64_t));
        A358423_fcap = nc;
    }
    A358423_found[A358423_fcnt++] = k;
}

static void A358423_stage(void)
{
    /* snapshot frequencies of distinct values in ascending order */
    size_t d = 0;
    for (uint64_t v = 1; v <= A358423_maxv; ++v) {
        if (A358423_cnt[v] != 0) {
            if (d >= A358423_bufcap) {
                size_t nc = A358423_bufcap ? A358423_bufcap * 2 : 1024;
                A358423_buf = (uint64_t *)realloc(A358423_buf, nc * sizeof(uint64_t));
                A358423_bufcap = nc;
            }
            A358423_buf[d++] = A358423_cnt[v];
        }
    }
    for (size_t i = 0; i < d; ++i) {
        uint64_t c = A358423_buf[i];
        ++A358423_len;
        if (c == 5) A358423_record(A358423_len);
        A358423_ensure_cnt(c);
        A358423_cnt[c]++;
        if (c > A358423_maxv) A358423_maxv = c;
    }
}

seq_t a(idx_t n)
{
    if (A358423_len == 0) {
        A358423_ensure_cnt(1);
        A358423_cnt[1] = 1;
        A358423_maxv = 1;
        A358423_len = 1;   /* A030717(1) = 1 */
    }
    while (A358423_fcnt < (size_t)n) A358423_stage();
    return (seq_t)A358423_found[n - 1];
}
