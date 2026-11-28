/*
 * A080971  A014486-encodings of the trees whose interior zigzag-tree
 *          (Stanley's c) is not branch-reduced (in the sense defined by
 *          Donaghey).
 * https://oeis.org/A080971
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A014486(A080970(n)); computed by search: enumerate Dyck
 *            words in A014486 order, keep those whose binary tree (word = 1 L
 *            0 R) has a node with a single child on the same side as its
 *            parent edge
 * Range:     u8 n <= 9, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 50 terms through n = 49 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

#define A080971_DIR_NONE  0
#define A080971_DIR_LEFT  1
#define A080971_DIR_RIGHT 2

static seq_t *A080971_found = NULL;
static size_t A080971_cnt = 0;
static size_t A080971_cap = 0;
static int A080971_next_k = 1;

static void A080971_push(seq_t v)
{
    if (A080971_cnt == A080971_cap) {
        size_t nc = A080971_cap ? A080971_cap * 2 : 64;
        seq_t *p = mem_resize(seq_t, A080971_found, nc);
        if (!p) return;
        A080971_found = p;
        A080971_cap = nc;
    }
    A080971_found[A080971_cnt++] = v;
}

static bool A080971_bad(const int *bits, int lo, int hi, int dir)
{
    int h, m, Llo, Lhi, Rlo, Rhi;
    bool lempty, rempty;
    if (lo >= hi) return false;
    h = 0;
    m = lo;
    for (;;) {
        h += bits[m] ? 1 : -1;
        if (h == 0) break;
        m++;
    }
    Llo = lo + 1; Lhi = m;
    Rlo = m + 1;  Rhi = hi;
    lempty = (Llo >= Lhi);
    rempty = (Rlo >= Rhi);
    if (!lempty && rempty && dir == A080971_DIR_LEFT) return true;
    if (lempty && !rempty && dir == A080971_DIR_RIGHT) return true;
    if (A080971_bad(bits, Llo, Lhi, A080971_DIR_LEFT)) return true;
    return A080971_bad(bits, Rlo, Rhi, A080971_DIR_RIGHT);
}

static void A080971_gen(int *buf, int L, int pos, int ones, int zeros)
{
    if (pos == L) {
        if (A080971_bad(buf, 0, L, A080971_DIR_NONE)) {
            seq_t v = 0;
            int i;
            for (i = 0; i < L; i++) {
                v = v << 1;
                if (buf[i]) v = v | 1;
            }
            A080971_push(v);
        }
        return;
    }
    if (zeros < ones) {
        buf[pos] = 0;
        A080971_gen(buf, L, pos + 1, ones, zeros + 1);
    }
    if (ones < L / 2) {
        buf[pos] = 1;
        A080971_gen(buf, L, pos + 1, ones + 1, zeros);
    }
}

seq_t a(idx_t n)
{
    int buf[128];
    while ((idx_t)A080971_cnt <= n) {
        int k = A080971_next_k;
        int L = 2 * k;
        if (L > 128) break;
        buf[0] = 1;
        A080971_gen(buf, L, 1, 1, 0);
        A080971_next_k++;
    }
    if ((idx_t)A080971_cnt <= n) return (seq_t)0;
    return A080971_found[n];
}
