/*
 * A080313  Breadth-first-wise A014486-like encoding of A080299-trees.
 * https://oeis.org/A080313
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = BFS encoding of the binary tree of the Dyck word
 *            A080299(n) (w = 1 L 0 R -> node with subtrees L, R): visit nodes
 *            in breadth-first order, write 1 for an internal node and 0 for a
 *            leaf, drop the final 0, read as binary. A080299(n) comes from
 *            A014486(n) by replacing each 0 with 100 and appen...
 * Range:     u8 n <= 1, u16 n <= 8, u32 n <= 30, u64 n <= 30, u128 n <= 30,
 *            big any n
 * Validated: partial, pass, 31 terms through n = 30 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A080313_R 76
#define A080313_H 80

static uint64_t A080313_ways[A080313_R][A080313_H];
static int A080313_init = 0;

static void A080313_setup(void)
{
    int r, h;
    if (A080313_init) return;
    A080313_ways[0][0] = 1;
    for (r = 1; r < A080313_R; r++) {
        for (h = 0; h < A080313_H - 1; h++) {
            uint64_t v = A080313_ways[r - 1][h + 1];
            if (h > 0) v += A080313_ways[r - 1][h - 1];
            A080313_ways[r][h] = v;
        }
    }
    A080313_init = 1;
}

/* write the n-th Dyck word (A014486 order) into bits, return its length */
static int A080313_dyck_bits(idx_t n, unsigned char *bits)
{
    int k, i, h;
    uint64_t m;
    if (n == 0) return 0;
    m = (uint64_t)(n - 1);
    for (k = 1; k < 37; k++) {
        uint64_t c = A080313_ways[2 * k][0];
        if (m < c) break;
        m -= c;
    }
    h = 0;
    for (i = 0; i < 2 * k; i++) {
        int rem = 2 * k - i - 1;
        int bit = 1;
        if (h > 0) {
            uint64_t cnt = A080313_ways[rem][h - 1];
            if (m < cnt) bit = 0;
            else m -= cnt;
        }
        if (bit) h++; else h--;
        bits[i] = (unsigned char)bit;
    }
    return 2 * k;
}

/* parse Dyck word b[pos..end) as w = 1 L 0 R; returns node id or -1 */
static int A080313_parse(const unsigned char *b, int pos, int end,
                         int *lc, int *rc, int *cnt)
{
    int id, j, depth;
    if (pos >= end) return -1;
    id = (*cnt)++;
    depth = 0;
    for (j = pos; j < end; j++) {
        depth += b[j] ? 1 : -1;
        if (depth == 0) break;
    }
    lc[id] = A080313_parse(b, pos + 1, j, lc, rc, cnt);
    rc[id] = A080313_parse(b, j + 1, end, lc, rc, cnt);
    return id;
}

seq_t a(idx_t n)
{
    unsigned char w[256], t[256], out[300];
    int lc[200], rc[200], q[400];
    int wl, tl, i, cnt, head, tail, ol;
    seq_t res;

    A080313_setup();
    wl = A080313_dyck_bits(n, w);

    tl = 0;
    if (wl == 0) {
        t[tl++] = 1; t[tl++] = 0;
    } else {
        for (i = 0; i < wl; i++) {
            if (w[i]) t[tl++] = 1;
            else { t[tl++] = 1; t[tl++] = 0; t[tl++] = 0; }
        }
        t[tl++] = 1; t[tl++] = 0;
    }

    cnt = 0;
    q[0] = A080313_parse(t, 0, tl, lc, rc, &cnt);
    head = 0; tail = 1; ol = 0;
    while (head < tail) {
        int x = q[head++];
        if (x < 0) {
            out[ol++] = 0;
        } else {
            out[ol++] = 1;
            q[tail++] = lc[x];
            q[tail++] = rc[x];
        }
    }
    /* drop the final 0 */
    ol--;
    res = 0;
    for (i = 0; i < ol; i++) {
        res = (res << 1) | (seq_t)out[i];
    }
    return res;
}
