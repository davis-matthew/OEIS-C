/*
 * A399184  First differences of A164888.
 * https://oeis.org/A399184
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A164888(n+1) - A164888(n); A164888 built greedily by
 *            search (smallest a such that a, a+k, a+2k are all unused)
 * Range:     i8 n <= 19999, i16 n <= 19999, i32 n <= 19999, i64 n <= 19999,
 *            i128 n <= 19999, big any n
 * Validated: full, pass, 19999 terms through n = 19999 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static size_t *A164888_vals = NULL;
static size_t A164888_cap = 0;
static size_t A164888_len = 0;
static unsigned char *A164888_used = NULL;
static size_t A164888_ucap = 0;

static void A164888_grow_used(size_t need)
{
    if (need < A164888_ucap) return;
    size_t nc = A164888_ucap ? A164888_ucap * 2 : 1024;
    while (nc <= need) nc <<= 1;
    unsigned char *t = (unsigned char *)realloc(A164888_used, nc);
    if (!t) abort();
    memset(t + A164888_ucap, 0, nc - A164888_ucap);
    A164888_used = t;
    A164888_ucap = nc;
}

static void A164888_extend(size_t n)
{
    if (A164888_len >= n) return;
    if (A164888_cap < n) {
        size_t nc = A164888_cap ? A164888_cap * 2 : 1024;
        while (nc < n) nc <<= 1;
        size_t *t = (size_t *)realloc(A164888_vals, nc * sizeof(size_t));
        if (!t) abort();
        A164888_vals = t;
        A164888_cap = nc;
    }
    for (size_t k = A164888_len + 1; k <= n; ++k) {
        size_t cand = 1;
        for (;;) {
            A164888_grow_used(cand + 2 * k);
            if (!A164888_used[cand] && !A164888_used[cand + k] && !A164888_used[cand + 2 * k])
                break;
            ++cand;
        }
        A164888_vals[k - 1] = cand;
        A164888_used[cand] = 1;
        A164888_used[cand + k] = 1;
        A164888_used[cand + 2 * k] = 1;
    }
    A164888_len = n;
}

seq_t a(idx_t n)
{
    size_t m = (size_t)n;
    A164888_extend(m + 1);
    seq_t hi = (seq_t)A164888_vals[m];
    seq_t lo = (seq_t)A164888_vals[m - 1];
    return hi - lo;
}
