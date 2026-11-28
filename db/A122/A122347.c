/*
 * A122347  Row 6 of A122201.
 * https://oeis.org/A122347
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = signature permutation of the FORK-recursive Catalan
 *            automorphism derived from A089853 (row 6 of A122201): apply
 *            A089853 to the tree, then recurse on both subtrees of the
 *            result. Ranks are in the A014486 order
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 70 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

#define A122347_MAXL 72

static uint64_t A122347_ways[A122347_MAXL + 2][A122347_MAXL + 2];
static uint64_t A122347_cat[40];
static int A122347_init = 0;

static void A122347_setup(void)
{
    int r, b;
    if (A122347_init) return;
    for (r = 0; r <= A122347_MAXL; r++)
        for (b = 0; b <= A122347_MAXL; b++)
            A122347_ways[r][b] = 0;
    A122347_ways[0][0] = 1;
    for (r = 1; r <= A122347_MAXL; r++) {
        for (b = 0; b <= A122347_MAXL; b++) {
            uint64_t v = 0;
            if (b + 1 <= A122347_MAXL) v += A122347_ways[r - 1][b + 1];
            if (b > 0) v += A122347_ways[r - 1][b - 1];
            A122347_ways[r][b] = v;
        }
    }
    A122347_cat[0] = 1;
    for (r = 0; r < 35; r++)
        A122347_cat[r + 1] = A122347_cat[r] * (uint64_t)(2 * (2 * r + 1)) / (uint64_t)(r + 2);
    A122347_init = 1;
}

/* index of matching 0 for the 1 at position s */
static int A122347_match(const char *w, int s)
{
    int d = 0, i = s;
    for (;; i++) {
        if (w[i]) d++; else d--;
        if (d == 0) return i;
    }
}

/* the non-recursive automorphism A089853 on a Dyck word w of length len > 0 */
static void A122347_foo(const char *w, int len, char *o)
{
    int m = A122347_match(w, 0);
    int p;
    if (m == len - 1) {
        for (p = 0; p < len; p++) o[p] = w[p];
    } else {
        int ys = m + 1;
        int bm = A122347_match(w, ys);
        int q = 0, i;
        o[q++] = 1;
        for (i = bm + 1; i < len; i++) o[q++] = w[i];
        o[q++] = 0;
        o[q++] = 1;
        for (i = 1; i < m; i++) o[q++] = w[i];
        o[q++] = 0;
        for (i = ys + 1; i < bm; i++) o[q++] = w[i];
    }
}

/* FORK recursion: apply foo, then recurse on both parts; appends to out */
static void A122347_fork(const char *w, int len, char *out, int *q)
{
    char t[A122347_MAXL + 2];
    int m;
    if (len == 0) return;
    A122347_foo(w, len, t);
    m = A122347_match(t, 0);
    out[(*q)++] = 1;
    A122347_fork(t + 1, m - 1, out, q);
    out[(*q)++] = 0;
    A122347_fork(t + m + 1, len - m - 1, out, q);
}

seq_t a(idx_t n)
{
    char w[A122347_MAXL + 2], o[A122347_MAXL + 2];
    int k, len, pos, bal, q;
    uint64_t m_idx, cum = 0, idx;

    if (n == 0) return (seq_t)0;
    A122347_setup();
    m_idx = (uint64_t)n - 1;
    k = 1;
    while (cum + A122347_cat[k] <= m_idx) {
        cum += A122347_cat[k];
        k++;
    }
    idx = m_idx - cum;
    len = 2 * k;

    /* unrank */
    bal = 0;
    for (pos = 0; pos < len; pos++) {
        int rem = len - pos;
        uint64_t c0 = 0;
        if (bal > 0) c0 = A122347_ways[rem - 1][bal - 1];
        if (idx < c0) { w[pos] = 0; bal--; }
        else { idx -= c0; w[pos] = 1; bal++; }
    }

    q = 0;
    A122347_fork(w, len, o, &q);

    /* rank */
    {
        uint64_t r = 0, base = 0;
        int j;
        for (j = 1; j < k; j++) base += A122347_cat[j];
        bal = 0;
        for (pos = 0; pos < len; pos++) {
            int rem = len - pos;
            if (o[pos]) {
                if (bal > 0) r += A122347_ways[rem - 1][bal - 1];
                bal++;
            } else {
                bal--;
            }
        }
        return (seq_t)(base + r + 1);
    }
}
