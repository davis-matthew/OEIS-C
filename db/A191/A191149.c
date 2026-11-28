/*
 * A191149  Integers in (2+A191113)/4; contains A191113 as a proper
 *          subsequence.
 * https://oeis.org/A191149
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = (A191113(k)+2)/4 for the n-th k with A191113(k) == 2 (mod
 *            4); A191113 is built by merging the sorted streams 3x-2 and 4x-2
 *            over its own terms, starting from a(1) = 1
 * Range:     u8 n <= 20, u16 n <= 73, u32 n <= 73, u64 n <= 73, u128 n <= 73,
 *            big any n
 * Validated: partial, pass, 73 terms through n = 73 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A191149_c = NULL;   /* A191113 terms */
static size_t A191149_clen = 0, A191149_ccap = 0;
static size_t A191149_i = 1, A191149_j = 0; /* i starts at 1: 3*1-2 = 1 is a fixed point */
static size_t A191149_scan = 0;   /* next index in cache to examine */
static seq_t *A191149_r = NULL;   /* answers */
static size_t A191149_rlen = 0, A191149_rcap = 0;

static void A191149_pushc(seq_t v) {
    if (A191149_clen == A191149_ccap) {
        size_t nc = A191149_ccap ? A191149_ccap * 2 : 64;
        seq_t *t = mem_resize(seq_t, A191149_c, nc);
        if (!t) abort();
        A191149_c = t; A191149_ccap = nc;
    }
    A191149_c[A191149_clen++] = v;
}

static void A191149_pushr(seq_t v) {
    if (A191149_rlen == A191149_rcap) {
        size_t nc = A191149_rcap ? A191149_rcap * 2 : 64;
        seq_t *t = mem_resize(seq_t, A191149_r, nc);
        if (!t) abort();
        A191149_r = t; A191149_rcap = nc;
    }
    A191149_r[A191149_rlen++] = v;
}

static void A191149_step(void) {
    if (A191149_clen == 0) { A191149_pushc((seq_t)1); return; }
    seq_t last = A191149_c[A191149_clen - 1];
    for (;;) {
        bool hu = A191149_i < A191149_clen;
        bool hv = A191149_j < A191149_clen;
        seq_t u = 0, v = 0, m;
        if (hu) u = 3 * A191149_c[A191149_i] - 2;
        if (hv) v = 4 * A191149_c[A191149_j] - 2;
        if (hu && hv) m = u < v ? u : v;
        else if (hu) m = u;
        else m = v;
        if (hu && u == m) A191149_i++;
        if (hv && v == m) A191149_j++;
        if (m > last) { A191149_pushc(m); return; }
    }
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    while (A191149_rlen < (size_t)n) {
        while (A191149_scan >= A191149_clen) A191149_step();
        seq_t x = A191149_c[A191149_scan++];
        if (x % 4 == 2) A191149_pushr((x + 2) / 4);
    }
    return A191149_r[(size_t)n - 1];
}
