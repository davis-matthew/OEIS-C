/*
 * A080314  Breadth-first-wise A063171-like-encoding of A080299-trees.
 * https://oeis.org/A080314
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A007088(A080313(n)): take the A080299(n) word, read it as
 *            a binary tree in preorder (1 = internal node, 0 = leaf, with the
 *            final leaf implicit), list the nodes breadth-first (1 = internal
 *            node, 0 = leaf), drop the last 0, and write the bits as decimal
 *            digits
 * Range:     u8 n <= 0, u16 n <= 0, u32 n <= 3, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A080314_R 76
#define A080314_H 78

static uint64_t A080314_ways[A080314_R][A080314_H];
static int A080314_init = 0;

static void A080314_setup(void)
{
    int r, h;
    if (A080314_init) return;
    A080314_ways[0][0] = 1;
    for (r = 1; r < A080314_R; r++) {
        for (h = 0; h < A080314_H - 1; h++) {
            uint64_t v = A080314_ways[r - 1][h + 1];
            if (h > 0) v += A080314_ways[r - 1][h - 1];
            A080314_ways[r][h] = v;
        }
    }
    A080314_init = 1;
}

static unsigned char A080314_w[200];
static int A080314_wlen;
static int A080314_pos;
static int A080314_cnt;
static int A080314_L[200];
static int A080314_Rt[200];

/* preorder parse: 1 = internal node (then left, right), 0 or end = leaf */
static int A080314_parse(void)
{
    int node, l, r;
    if (A080314_pos >= A080314_wlen || A080314_w[A080314_pos] == 0) {
        A080314_pos++;
        return -1;
    }
    A080314_pos++;
    node = A080314_cnt++;
    l = A080314_parse();
    r = A080314_parse();
    A080314_L[node] = l;
    A080314_Rt[node] = r;
    return node;
}

seq_t a(idx_t n)
{
    int k, i, h;
    unsigned char d[80];
    int dlen = 0;
    seq_t res;
    int queue[400];
    unsigned char out[400];
    int olen = 0;
    int qh, qt;

    A080314_setup();
    A080314_wlen = 0;

    if (n == 0) {
        A080314_w[A080314_wlen++] = 1;
        A080314_w[A080314_wlen++] = 0;
    } else {
        uint64_t m = (uint64_t)(n - 1);
        for (k = 1; k < 37; k++) {
            uint64_t c = A080314_ways[2 * k][0];
            if (m < c) break;
            m -= c;
        }
        if (k > 36) k = 36;
        h = 0;
        for (i = 0; i < 2 * k; i++) {
            int rem = 2 * k - i - 1;
            int bit = 1;
            if (h > 0) {
                uint64_t cnt = A080314_ways[rem][h - 1];
                if (m < cnt) bit = 0;
                else m -= cnt;
            }
            if (bit) h++; else h--;
            d[dlen++] = (unsigned char)bit;
        }
        for (i = 0; i < dlen; i++) {
            if (d[i]) {
                A080314_w[A080314_wlen++] = 1;
            } else {
                A080314_w[A080314_wlen++] = 1;
                A080314_w[A080314_wlen++] = 0;
                A080314_w[A080314_wlen++] = 0;
            }
        }
        A080314_w[A080314_wlen++] = 1;
        A080314_w[A080314_wlen++] = 0;
    }

    A080314_pos = 0;
    A080314_cnt = 0;
    {
        int root = A080314_parse();
        qh = 0; qt = 0;
        queue[qt++] = root;
    }
    while (qh < qt) {
        int v = queue[qh++];
        if (v < 0) {
            out[olen++] = 0;
        } else {
            out[olen++] = 1;
            queue[qt++] = A080314_L[v];
            queue[qt++] = A080314_Rt[v];
        }
    }
    if (olen > 0) olen--; /* drop the final leaf */

    res = 0;
    for (i = 0; i < olen; i++) {
        res = res * 10 + (int)out[i];
    }
    return res;
}
