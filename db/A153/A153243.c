/*
 * A153243  Positions of balanced binary trees in A014486, i.e., trees where
 *          number of vertices in the right subtree = number of vertices in
 *          the left subtree.
 * https://oeis.org/A153243
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position in A014486 of the n-th balanced binary tree
 *            (Dyck word 1 L 0 R with |L| = |R|); computed by unranking L and
 *            R and ranking the whole word with ballot-path counts
 * Range:     u8 n <= 6, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 47 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static void unrank_dyck(int m, seq_t r, const seq_t *W, int D, unsigned char *bits)
{
    int h = 0, pos;
    for (pos = 0; pos < 2 * m; pos++) {
        int rem = 2 * m - pos - 1;
        if (h > 0) {
            seq_t c = W[rem * D + (h - 1)];
            if (r < c) {
                bits[pos] = 0;
                h--;
                continue;
            }
            r -= c;
        }
        bits[pos] = 1;
        h++;
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    static seq_t cat[64];
    static int cat_init = 0;
    int i, j;
    if (!cat_init) {
        cat[0] = (seq_t)1;
        for (i = 1; i < 64; i++) {
            seq_t s = (seq_t)0;
            for (j = 0; j < i; j++) s += cat[j] * cat[i - 1 - j];
            cat[i] = s;
        }
        cat_init = 1;
    }

    seq_t r = (seq_t)(n - 1);
    int m = 0;
    for (; m < 62; m++) {
        seq_t cnt = cat[m] * cat[m];
        if (r < cnt) break;
        r -= cnt;
    }
    seq_t li = r / cat[m];
    seq_t ri = r % cat[m];

    int k = 2 * m + 1;          /* number of pairs */
    int S = 2 * k;              /* total steps */
    int D = S + 2;
    seq_t *W = mem_new(seq_t, (size_t)D * (size_t)D);
    W[0] = (seq_t)1;
    int rr, h;
    for (rr = 1; rr <= S; rr++) {
        for (h = 0; h < D; h++) {
            seq_t v = (seq_t)0;
            if (h > 0) v += W[(rr - 1) * D + h - 1];
            if (h + 1 < D) v += W[(rr - 1) * D + h + 1];
            W[rr * D + h] = v;
        }
    }

    unsigned char bits[300];
    bits[0] = 1;
    unrank_dyck(m, li, W, D, bits + 1);
    bits[1 + 2 * m] = 0;
    unrank_dyck(m, ri, W, D, bits + 2 + 2 * m);

    seq_t rank = (seq_t)0;
    h = 0;
    for (i = 0; i < S; i++) {
        int rem = S - i - 1;
        if (bits[i]) {
            if (h > 0) rank += W[rem * D + (h - 1)];
            h++;
        } else {
            h--;
        }
    }

    seq_t off = (seq_t)0;
    for (i = 0; i < k; i++) off += W[(2 * i) * D + 0];

    seq_t res = off + rank;
    mem_free(W);
    return res;
}
