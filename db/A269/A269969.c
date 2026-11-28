/*
 * A269969  Index of first occurrence of -n in A269783.
 * https://oeis.org/A269969
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   least i with A269783(i) = -n; A269783(0) = 0, a(j+1) = m + (-1)^(c - [m>0]) floor(c/2)
 *            where m = a(j) and c = number of occurrences of m among a(0..j)
 * Range:     u8 n <= 15, u16 n <= 686, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

/* A269783 is simulated with 64-bit values and an occurrence counter per value
   (values stay small: |a(i)| = O(sqrt i)) */
static int64_t cur = 0;
static uint64_t pos = 0;                 /* a(pos) = cur */
static uint32_t *cnt = NULL;             /* cnt[v + OFF] */
static int64_t OFF = 0;
static int64_t *first = NULL;            /* first[m] = least i with a(i) = -m, -1 if not yet */
static uint64_t fcap = 0;

static void grow_cnt(int64_t v)
{
    int64_t need = v < 0 ? -v : v;
    if (need < OFF) return;
    int64_t NO = OFF ? 2 * OFF : 1024;
    while (NO <= need) NO *= 2;
    uint32_t *nc = (uint32_t *)calloc((size_t)(2 * NO + 1), sizeof(uint32_t));
    if (cnt) for (int64_t i = -OFF; i <= OFF; i++) nc[i + NO] = cnt[i + OFF];
    free(cnt);
    cnt = nc; OFF = NO;
}

static void note(int64_t v, uint64_t i)
{
    if (v > 0) return;
    uint64_t m = (uint64_t)(-v);
    if (m >= fcap) {
        uint64_t nc = fcap ? 2 * fcap : 1024;
        while (nc <= m) nc *= 2;
        first = (int64_t *)realloc(first, nc * sizeof(int64_t));
        for (uint64_t t = fcap; t < nc; t++) first[t] = -1;
        fcap = nc;
    }
    if (first[m] < 0) first[m] = (int64_t)i;
}

seq_t a(idx_t n)
{
    uint64_t m = (uint64_t)n;
    if (!cnt) { grow_cnt(0); note(0, 0); }
    while (m >= fcap || first[m] < 0) {
        grow_cnt(cur);
        uint32_t c = ++cnt[cur + OFF];
        int64_t step = (int64_t)(c / 2);
        int e = (int)((c - (cur > 0 ? 1 : 0)) & 1);
        cur = cur + (e ? -step : step);
        pos++;
        note(cur, pos);
    }
    return (seq_t)first[m];
}
