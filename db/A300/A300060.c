/*
 * A300060  Number of domino tilings of the diagram of the integer partition
 *          with Heinz number n.
 * https://oeis.org/A300060
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Number of domino tilings of the Young diagram of the
 *            integer partition whose Heinz number is n
 * Range:     u8 n <= 1680, u16 n <= 7920, u32 n <= 44520, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-22)
 * Helpers:   factor_u64, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/mem.h"

/* prime handling: pi(p) for the prime factors of n, from a sieve that grows
   to the largest factor (the old fixed table stopped at 10000, so 10009 got
   index 0 and larger factors read past the table) */
static unsigned *A300060_pi = NULL;   /* A300060_pi[x] = pi(x) */
static uint64_t A300060_lim = 0;

static unsigned prime_index(uint64_t p)
{
    if (p > A300060_lim) {
        uint64_t lim = p < 10000 ? 10000 : 2 * p, i, j;
        unsigned char *c = (unsigned char *)calloc(lim + 1, 1);
        unsigned cnt = 0;
        A300060_pi = (unsigned *)realloc(A300060_pi, (lim + 1) * sizeof(unsigned));
        if (!c || !A300060_pi) exit(EXIT_FAILURE);
        for (i = 2; i * i <= lim; i++)
            if (!c[i]) for (j = i * i; j <= lim; j += i) c[j] = 1;
        for (i = 0; i <= lim; i++) {
            if (i >= 2 && !c[i]) cnt++;
            A300060_pi[i] = cnt;
        }
        free(c);
        A300060_lim = lim;
    }
    return A300060_pi[p];
}

/* tiling of a single column ---------------------------------------------- */
static void dfs_fill(int pos, int h, int currMask, int nextMask,
                     seq_t val, seq_t *next_counts)
{
    while (pos < h && ((currMask >> pos) & 1)) pos++;
    if (pos == h) {
        next_counts[nextMask] += val;
        return;
    }
    /* vertical domino */
    if (pos + 1 < h && ((currMask >> (pos + 1)) & 1) == 0) {
        int newMask = currMask | (1 << pos) | (1 << (pos + 1));
        dfs_fill(pos + 2, h, newMask, nextMask, val, next_counts);
    }
    /* horizontal domino */
    int newMask2 = currMask | (1 << pos);
    dfs_fill(pos + 1, h, newMask2, nextMask | (1 << pos), val, next_counts);
}

/* main sequence function --------------------------------------------------- */
seq_t a(idx_t n)
{
    if (n == 0) return 0;               /* outside sequence scope, guard */
    /* factor n */
    uint64_t pf[64];
    uint64_t ex[64];
    size_t pc;
    factor_u64(n, pf, ex, &pc);          /* provided helper */

    /* build partition parts (indices of primes) */
    int parts[64];
    size_t part_cnt = 0;
    for (size_t i = 0; i < pc; ++i) {
        unsigned idx = prime_index(pf[i]);
        for (uint64_t j = 0; j < ex[i]; ++j)
            parts[part_cnt++] = idx;
    }

    if (part_cnt == 0) return (seq_t)1;  /* empty diagram */

    /* compute width (max part size) and column heights */
    int width = 0;
    for (size_t i = 0; i < part_cnt; ++i)
        if (parts[i] > width) width = parts[i];

    int *heights = (int *)calloc(width, sizeof(int));
    for (size_t i = 0; i < part_cnt; ++i)
        for (int j = 0; j < parts[i]; ++j)
            heights[j]++;

    int maxHeight = (int)part_cnt;          /* number of rows */
    size_t masks = 1ULL << maxHeight;
    seq_t *cur = mem_new(seq_t, masks);
    seq_t *nxt = mem_new(seq_t, masks);
    cur[0] = (seq_t)1;

    for (int col = 0; col < width; ++col) {
        int h = heights[col];
        mem_set(nxt, 0, masks * sizeof(seq_t));

        for (size_t mask = 0; mask < masks; ++mask) {
            seq_t ways = cur[mask];
            if (!ways) continue;
            /* discard masks that touch non‑existent cells in this column */
            if (h >= 0 && (mask & ~((h == 0 ? 0ULL : ((1ULL << h) - 1))))) continue;
            dfs_fill(0, h, (int)mask, 0, ways, nxt);
        }
        seq_t *tmp = cur; cur = nxt; nxt = tmp;
    }

    seq_t result = cur[0];   /* must end with no pending horizontal domino */

    free(heights);
    mem_free(cur);
    mem_free(nxt);
    return result;
}
