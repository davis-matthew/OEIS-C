/*
 * A210613  Records in A210612.
 * https://oeis.org/A210613
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = n-th strict record of A210612, where A210612(k) = L_k -
 *            #{visited Recaman values < L_k}, L_k = max of Recaman a(0..k);
 *            computed by simulation
 * Range:     u8 n <= 11, u16 n <= 38, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 38 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static unsigned char *rc_vis = NULL;
static size_t rc_cap = 0;
static seq_t *rc_rec = NULL;
static size_t rc_rec_cap = 0;
static size_t rc_rec_len = 0;
static bool rc_init = false;
static seq_t rc_last = 0, rc_max = 0, rc_below = 0, rc_total = 0, rc_best = 0;
static bool rc_has_best = false;
static idx_t rc_stage = 0;

static void rc_grow_vis(size_t need) {
    if (need <= rc_cap) return;
    size_t nc = rc_cap ? rc_cap : 1024;
    while (nc < need) nc <<= 1;
    unsigned char *p = mem_new(unsigned char, nc);
    if (rc_vis) {
        for (size_t i = 0; i < rc_cap; i++) p[i] = rc_vis[i];
        mem_free(rc_vis);
    }
    rc_vis = p;
    rc_cap = nc;
}

static void rc_step(void) {
    if (!rc_init) {
        rc_init = true;
        rc_grow_vis(1024);
        rc_vis[0] = 1;
        rc_last = 0; rc_max = 0; rc_below = 0; rc_total = 1; rc_stage = 0;
    }
    rc_stage++;
    seq_t v;
    bool done = false;
    v = rc_last + (seq_t)rc_stage;
    if (rc_last > (seq_t)rc_stage) {
        seq_t c = rc_last - (seq_t)rc_stage;
        if (!rc_vis[(size_t)c]) { v = c; done = true; }
    }
    (void)done;
    rc_grow_vis((size_t)v + 1);
    if (!rc_vis[(size_t)v]) {
        rc_vis[(size_t)v] = 1;
        if (v > rc_max) {
            rc_below = rc_total;
            rc_max = v;
        } else {
            rc_below++;
        }
        rc_total++;
    }
    rc_last = v;
    seq_t s = rc_max - rc_below;
    if (!rc_has_best || s > rc_best) {
        rc_has_best = true;
        rc_best = s;
        if (rc_rec_len >= rc_rec_cap) {
            size_t nc = rc_rec_cap ? rc_rec_cap * 2 : 64;
            rc_rec = mem_resize(seq_t, rc_rec, nc);
            rc_rec_cap = nc;
        }
        rc_rec[rc_rec_len++] = s;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while ((idx_t)rc_rec_len < n) rc_step();
    return rc_rec[(size_t)(n - 1)];
}
