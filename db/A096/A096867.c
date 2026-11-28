/*
 * A096867  Records in A068189 (smallest number k such that n = product of
 *          nonzero digits of k, or 0 if no such k exists).
 * https://oeis.org/A096867
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = n-th record value of A068189 (search). For digit-length
 *            L, the smallest product of a minimal digit string is 2*5^(L-1),
 *            so a string v of length L is a record iff prod(v) < 2*5^L and
 *            prod(v) < prod(w) for every larger minimal string w of length L.
 *            Records are found by enumerating these few...
 * Range:     u8 n <= 22, u16 n <= 57, u32 n <= 109, u64 n <= 225,
 *            u128 n <= 456, big any n
 * Validated: full, pass, 1707 terms through n = 1707 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

struct A096867_rec { int cnt[10]; };
struct A096867_cand { int cnt[10]; uint64_t q; };

static struct A096867_rec *A096867_r = 0;
static size_t A096867_rn = 0, A096867_rcap = 0;
static int A096867_L = 0;

static void A096867_push(const int *cnt)
{
    if (A096867_rn == A096867_rcap) {
        A096867_rcap = A096867_rcap ? A096867_rcap * 2 : 256;
        A096867_r = (struct A096867_rec *)realloc(A096867_r,
                        A096867_rcap * sizeof(struct A096867_rec));
    }
    for (int i = 0; i < 10; i++) A096867_r[A096867_rn].cnt[i] = cnt[i];
    A096867_rn++;
}

/* >0 if string a > string b (same length, digits nondecreasing) */
static int A096867_cmpstr(const int *a, const int *b)
{
    for (int v = 1; v <= 9; v++)
        if (a[v] != b[v]) return a[v] < b[v] ? 1 : -1;
    return 0;
}

static int A096867_desc(const void *x, const void *y)
{
    const struct A096867_cand *a = (const struct A096867_cand *)x;
    const struct A096867_cand *b = (const struct A096867_cand *)y;
    return A096867_cmpstr(b->cnt, a->cnt);
}

static void A096867_build(int L)
{
    /* tails: {}, {2}, {4}, {3}, {6}, {2,6} */
    static const int tlen[6] = {0, 1, 1, 1, 1, 2};
    static const uint64_t tprod[6] = {1, 2, 4, 3, 6, 12};
    uint64_t p5[12];
    p5[0] = 1;
    for (int i = 1; i < 12; i++) p5[i] = p5[i - 1] * 5;
    const uint64_t bound = 2 * p5[11];

    struct A096867_cand cands[400];
    int nc = 0;
    for (int c9 = 0; c9 <= 2; c9++)
    for (int c8 = 0; c8 <= 3; c8++)
    for (int c7 = 0; c7 <= 4; c7++)
    for (int t = 0; t < 6; t++) {
        int k = c9 + c8 + c7 + tlen[t];
        if (k > L) continue;
        uint64_t q = tprod[t];
        for (int i = 0; i < c9; i++) q *= 9;
        for (int i = 0; i < c8; i++) q *= 8;
        for (int i = 0; i < c7; i++) q *= 7;
        q *= p5[11 - k];
        if (q >= bound) continue;
        struct A096867_cand *c = &cands[nc++];
        for (int i = 0; i < 10; i++) c->cnt[i] = 0;
        c->cnt[9] = c9; c->cnt[8] = c8; c->cnt[7] = c7;
        c->cnt[5] = L - k;
        if (t == 1) c->cnt[2] = 1;
        else if (t == 2) c->cnt[4] = 1;
        else if (t == 3) c->cnt[3] = 1;
        else if (t == 4) c->cnt[6] = 1;
        else if (t == 5) { c->cnt[2] = 1; c->cnt[6] = 1; }
        c->q = q;
    }
    qsort(cands, (size_t)nc, sizeof(struct A096867_cand), A096867_desc);
    int isrec[400];
    uint64_t mn = bound;
    for (int i = 0; i < nc; i++) {
        isrec[i] = 0;
        if (cands[i].q < mn) { isrec[i] = 1; mn = cands[i].q; }
    }
    for (int i = nc - 1; i >= 0; i--)
        if (isrec[i]) A096867_push(cands[i].cnt);
}

seq_t a(idx_t n)
{
    if (A096867_rn == 0) {
        int one[10] = {0, 1, 0, 0, 0, 0, 0, 0, 0, 0};
        A096867_push(one);
    }
    while (A096867_rn < (size_t)n) {
        A096867_L++;
        A096867_build(A096867_L);
    }
    const struct A096867_rec *r = &A096867_r[(size_t)n - 1];
    seq_t res = (seq_t)0;
    for (int v = 1; v <= 9; v++)
        for (int i = 0; i < r->cnt[v]; i++)
            res = res * (seq_t)10 + (seq_t)v;
    return res;
}
