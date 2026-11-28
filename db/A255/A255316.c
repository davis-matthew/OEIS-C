/*
 * A255316  Distinct terms in triangle A255313, table read by rows.
 * https://oeis.org/A255316
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf
 * Formula:   search. Row m+1 of A088643 is built greedily (start at m+1,
 *            repeatedly take the largest unused j<m+1 with prev+j prime).
 *            A255313 row m is the sums of adjacent pairs. A255316 lists the
 *            distinct values of each such row in increasing order, flattened
 * Range:     u8 n <= 3336, u16 n <= 5012, u32 n <= 5012, u64 n <= 5012,
 *            u128 n <= 5012, big any n
 * Validated: full, pass, 5012 terms through n = 5012 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *d_vals = NULL;
static size_t d_len = 0;
static size_t d_cap = 0;
static unsigned long d_next_m = 2;

static void d_push(seq_t v)
{
    if (d_len == d_cap) {
        size_t nc = d_cap ? d_cap * 2 : 64;
        seq_t *p = mem_resize(seq_t, d_vals, nc);
        if (!p) exit(1);
        d_vals = p;
        d_cap = nc;
    }
    d_vals[d_len++] = v;
}

static void d_gen_row(unsigned long m)
{
    size_t lim = (size_t)m * 2 + 2;
    unsigned char *comp = (unsigned char *)calloc(lim + 1, 1);
    unsigned char *used = (unsigned char *)calloc((size_t)m + 1, 1);
    unsigned char *seen = (unsigned char *)calloc(lim + 1, 1);
    if (!comp || !used || !seen) exit(1);
    comp[0] = 1;
    comp[1] = 1;
    for (size_t i = 2; i * i <= lim; ++i)
        if (!comp[i])
            for (size_t j = i * i; j <= lim; j += i) comp[j] = 1;

    unsigned long prev = m;
    for (;;) {
        long cand = -1;
        for (long j = (long)m - 1; j >= 1; --j) {
            if (!used[j] && !comp[prev + (unsigned long)j]) { cand = j; break; }
        }
        if (cand < 0) break;
        used[cand] = 1;
        seen[prev + (unsigned long)cand] = 1;
        prev = (unsigned long)cand;
    }
    for (size_t v = 0; v <= lim; ++v)
        if (seen[v]) d_push((seq_t)v);
    free(comp);
    free(used);
    free(seen);
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while ((idx_t)d_len < n) {
        d_gen_row(d_next_m);
        ++d_next_m;
    }
    return d_vals[(size_t)(n - 1)];
}
