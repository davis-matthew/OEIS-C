/*
 * A076266  Largest k such that A005132(n+2*i) = A005132(n) - i for any
 *          0<=i<=k.
 * https://oeis.org/A076266
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = largest k with R(n+2i) = R(n) - i for 0<=i<=k, where R =
 *            A005132 (Recaman, R(0)=0); computed by direct simulation
 * Range:     u8 n <= 100, u16 n <= 102, u32 n <= 102, u64 n <= 102,
 *            u128 n <= 102, big any n
 * Validated: partial, pass, 102 terms through n = 102 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *R_cache = NULL;
static idx_t R_len = 0, R_cap = 0;
static unsigned char *R_vis = NULL;
static idx_t R_viscap = 0;

static void R_mark(seq_t v) {
    idx_t x = (idx_t)v;
    if (x >= R_viscap) {
        idx_t nc = R_viscap ? R_viscap : 1024;
        while (nc <= x) nc *= 2;
        unsigned char *nv = mem_new(unsigned char, nc);
        for (idx_t j = 0; j < R_viscap; j++) nv[j] = R_vis[j];
        if (R_vis) mem_free(R_vis);
        R_vis = nv;
        R_viscap = nc;
    }
    R_vis[x] = 1;
}

static void R_extend(idx_t m) {
    if (R_cap == 0) {
        R_cap = 1024;
        R_cache = mem_new(seq_t, R_cap);
        R_cache[0] = 0;
        R_len = 1;
        R_mark(0);
    }
    if (m >= R_cap) {
        idx_t nc = R_cap;
        while (nc <= m) nc *= 2;
        seq_t *nb = mem_new(seq_t, nc);
        for (idx_t j = 0; j < R_len; j++) nb[j] = R_cache[j];
        mem_free(R_cache);
        R_cache = nb;
        R_cap = nc;
    }
    while (R_len <= m) {
        idx_t i = R_len;
        seq_t prev = R_cache[i - 1];
        seq_t cur;
        if (prev >= (seq_t)i) {
            seq_t c = prev - (seq_t)i;
            idx_t ci = (idx_t)c;
            if (ci < R_viscap && R_vis[ci]) cur = prev + (seq_t)i;
            else cur = c;
        } else {
            cur = prev + (seq_t)i;
        }
        R_cache[i] = cur;
        R_mark(cur);
        R_len++;
    }
}

seq_t a(idx_t n) {
    R_extend(n + 2);
    seq_t base = (seq_t)0;
    idx_t k = 0;
    for (;;) {
        idx_t i = k + 1;
        R_extend(n + 2 * i);
        seq_t v = R_cache[n + 2 * i];
        seq_t r0 = R_cache[n];
        if (r0 >= (seq_t)i && v == r0 - (seq_t)i) k = i;
        else break;
    }
    base = (seq_t)k;
    return base;
}
