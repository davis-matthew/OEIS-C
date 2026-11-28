/*
 * A100054  Records in A100053.
 * https://oeis.org/A100054
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th record (strict new maximum) of A100053, the longest
 *            run of 0 cells in generation k of Rule 30; computed by direct
 *            simulation
 * Range:     u8 n <= 16, u16 n <= 16, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static uint8_t *r30_cur = NULL;
static uint8_t *r30_nxt = NULL;
static size_t r30_H = 0;       /* half width: positions -H..H stored at index pos+H */
static size_t r30_gen = 0;
static uint32_t *r30_rec = NULL;
static size_t r30_nrec = 0, r30_caprec = 0;
static long long r30_best = -1;

static void r30_push(uint32_t v)
{
    if (r30_nrec == r30_caprec) {
        size_t nc = r30_caprec ? r30_caprec * 2 : 64;
        uint32_t *p = (uint32_t *)realloc(r30_rec, nc * sizeof(uint32_t));
        if (!p) return;
        r30_rec = p;
        r30_caprec = nc;
    }
    r30_rec[r30_nrec++] = v;
}

static void r30_grow(size_t newH)
{
    size_t nl = 2 * newH + 1;
    uint8_t *c = (uint8_t *)calloc(nl, 1);
    uint8_t *x = (uint8_t *)calloc(nl, 1);
    if (r30_cur) {
        size_t shift = newH - r30_H;
        size_t ol = 2 * r30_H + 1;
        for (size_t i = 0; i < ol; ++i) c[i + shift] = r30_cur[i];
        free(r30_cur);
        free(r30_nxt);
    } else {
        c[newH] = 1;
    }
    r30_cur = c;
    r30_nxt = x;
    r30_H = newH;
}

static void r30_step(void)
{
    size_t g = r30_gen + 1;
    if (r30_H < g + 2) r30_grow(r30_H ? r30_H * 2 : 64);
    size_t lo = r30_H - g, hi = r30_H + g;
    long long first = -1, last = -1;
    for (size_t i = lo; i <= hi; ++i) {
        uint8_t l = r30_cur[i - 1], m = r30_cur[i], r = r30_cur[i + 1];
        uint8_t v = (uint8_t)(l ^ (m | r));
        r30_nxt[i] = v;
        if (v) {
            if (first < 0) first = (long long)i;
            last = (long long)i;
        }
    }
    uint32_t best = 0, run = 0;
    if (first >= 0) {
        for (long long i = first; i <= last; ++i) {
            if (r30_nxt[i] == 0) ++run;
            else { if (run > best) best = run; run = 0; }
        }
    }
    uint8_t *t = r30_cur; r30_cur = r30_nxt; r30_nxt = t;
    r30_gen = g;
    if ((long long)best > r30_best) {
        r30_best = (long long)best;
        r30_push(best);
    }
}

seq_t a(idx_t n)
{
    if (!r30_cur) {
        r30_grow(64);
        r30_gen = 0;
        r30_best = 0;
        r30_push(0);
    }
    while (r30_nrec <= (size_t)n) r30_step();
    return (seq_t)r30_rec[(size_t)n];
}
