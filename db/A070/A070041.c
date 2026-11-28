/*
 * A070041  Permutation of natural numbers induced by the automorphism df->bf
 *          (from the depth-first to breadth-first encoding) acting on the
 *          rooted planar binary trees encoded by A014486. (with one-based
 *          indexing).
 * https://oeis.org/A070041
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1-based lexicographic rank, among Dyck words of
 *            semilength K (K minimal with Catalan(K) >= n), of the word f(w),
 *            where w is the n-th such word. Here f(w) is the level-order (bf)
 *            code of the binary tree whose preorder (df) code is w
 * Range:     u8 n <= 132, u16 n <= 1430, u32 n <= 1430, u64 n <= 1430,
 *            u128 n <= 1430, big any n
 * Validated: full, pass, 1430 terms through n = 1430 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

#define A070041_MAXK 30
typedef unsigned long long A070041_u;

static A070041_u A070041_N[2 * A070041_MAXK + 2][2 * A070041_MAXK + 3];
static bool A070041_init = false;

static int A070041_L[A070041_MAXK + 2], A070041_R[A070041_MAXK + 2];
static int A070041_w[2 * A070041_MAXK + 4];
static int A070041_pos, A070041_cnt;

static void A070041_setup(void)
{
    int r, h;
    if (A070041_init) return;
    for (r = 0; r <= 2 * A070041_MAXK + 1; r++)
        for (h = 0; h <= 2 * A070041_MAXK + 2; h++)
            A070041_N[r][h] = 0;
    A070041_N[0][0] = 1;
    for (r = 1; r <= 2 * A070041_MAXK + 1; r++)
        for (h = 0; h <= 2 * A070041_MAXK + 1; h++) {
            A070041_u v = A070041_N[r - 1][h + 1];
            if (h > 0) v += A070041_N[r - 1][h - 1];
            A070041_N[r][h] = v;
        }
    A070041_init = true;
}

static int A070041_parse(void)
{
    int bit = A070041_w[A070041_pos++];
    if (bit == 0) return -1;
    int id = A070041_cnt++;
    int l = A070041_parse();
    int rr = A070041_parse();
    A070041_L[id] = l;
    A070041_R[id] = rr;
    return id;
}

seq_t a(idx_t n)
{
    int K = 1, i, len, h, r;
    A070041_u idx, rank;
    int q[2 * A070041_MAXK + 4];
    int qh, qt;
    int out[2 * A070041_MAXK + 4];

    A070041_setup();
    while (K < A070041_MAXK && A070041_N[2 * K][0] < (A070041_u)n) K++;
    len = 2 * K;
    idx = (A070041_u)n - 1;

    /* unrank */
    h = 0;
    for (i = 0; i < len; i++) {
        r = len - i - 1;
        if (h > 0) {
            A070041_u c = A070041_N[r][h - 1];
            if (idx < c) { A070041_w[i] = 0; h--; continue; }
            idx -= c;
        }
        A070041_w[i] = 1;
        h++;
    }
    A070041_w[len] = 0;

    /* parse preorder code into binary tree */
    A070041_pos = 0;
    A070041_cnt = 0;
    {
        int root = A070041_parse();
        /* level-order code */
        qh = 0; qt = 0;
        q[qt++] = root;
        i = 0;
        while (qh < qt) {
            int v = q[qh++];
            if (v < 0) { out[i++] = 0; }
            else {
                out[i++] = 1;
                q[qt++] = A070041_L[v];
                q[qt++] = A070041_R[v];
            }
        }
    }

    /* rank of out[0..len-1] */
    rank = 0;
    h = 0;
    for (i = 0; i < len; i++) {
        r = len - i - 1;
        if (out[i] == 1) {
            if (h > 0) rank += A070041_N[r][h - 1];
            h++;
        } else {
            h--;
        }
    }
    return (seq_t)rank + 1;
}
