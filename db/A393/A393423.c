/*
 * A393423  Distinct nonnegative values of A393422, in order of appearance and
 *          with offset 0.
 * https://oeis.org/A393423
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   rows of A393422 are row r = {Sum_{k=1}^{r-1} +-k^2}, signs
 *            ordered lexicographically from k=r-1 down with '+' before '-'.
 *            For each row, the new nonnegative values v are those whose
 *            (S(r-1)-v)/2 is a subset sum of {1^2..(r-1)^2}, where S(m) =
 *            m(m+1)(2m+1)/6. A greedy pass finds each value's first...
 * Range:     u8 n <= 117, u16 n <= 9874, u32 n <= 9874, u64 n <= 9874,
 *            u128 n <= 9874, big any n
 * Validated: full, pass, 9875 terms through n = 9874 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

#define A393423_MAXM 63

static unsigned char *A393423_ss[A393423_MAXM + 1];
static int A393423_ssk = -1;
static long long *A393423_terms = NULL;
static long long A393423_cnt = 0, A393423_cap = 0;
static unsigned char *A393423_seen = NULL;
static long long A393423_seensz = 0;
static int A393423_rows = 0;

typedef struct { uint64_t pat; long long v; } A393423_item;

static long long A393423_S(long long m) { return m * (m + 1) * (2 * m + 1) / 6; }

static void A393423_ensure_ss(int m)
{
    while (A393423_ssk < m) {
        int k = A393423_ssk + 1;
        long long sz = A393423_S(k) + 1, x;
        unsigned char *p = (unsigned char *)calloc((size_t)sz, 1);
        if (k == 0) {
            p[0] = 1;
        } else {
            unsigned char *q = A393423_ss[k - 1];
            long long qs = A393423_S(k - 1), sq = (long long)k * k;
            for (x = 0; x < sz; x++) {
                unsigned char b = 0;
                if (x <= qs && q[x]) b = 1;
                else if (x >= sq && x - sq <= qs && q[x - sq]) b = 1;
                p[x] = b;
            }
        }
        A393423_ss[k] = p;
        A393423_ssk = k;
    }
}

/* can sum_{j<=k} +-j^2 equal t ? */
static int A393423_reach(int k, long long t)
{
    long long s = A393423_S(k), d;
    if (t > s || t < -s) return 0;
    d = s - t;
    if (d & 1) return 0;
    return A393423_ss[k][d / 2];
}

static int A393423_cmp(const void *x, const void *y)
{
    const A393423_item *p = (const A393423_item *)x, *q = (const A393423_item *)y;
    if (p->pat < q->pat) return -1;
    if (p->pat > q->pat) return 1;
    return 0;
}

static void A393423_push(long long v)
{
    if (A393423_cnt >= A393423_cap) {
        A393423_cap = A393423_cap ? A393423_cap * 2 : 1024;
        A393423_terms = (long long *)realloc(A393423_terms, (size_t)A393423_cap * sizeof(long long));
    }
    A393423_terms[A393423_cnt++] = v;
}

static void A393423_row(int r)
{
    int m = r - 1, k;
    long long Sm = A393423_S(m), v, nc = 0;
    A393423_item *items;
    A393423_ensure_ss(m);
    if (Sm + 1 > A393423_seensz) {
        long long ns = Sm + 1;
        A393423_seen = (unsigned char *)realloc(A393423_seen, (size_t)ns);
        memset(A393423_seen + A393423_seensz, 0, (size_t)(ns - A393423_seensz));
        A393423_seensz = ns;
    }
    items = (A393423_item *)malloc(sizeof(A393423_item) * (size_t)(Sm / 2 + 2));
    for (v = Sm; v >= 0; v -= 2) {
        long long t;
        uint64_t pat = 0;
        if (A393423_seen[v]) continue;
        if (!A393423_ss[m][(Sm - v) / 2]) continue;
        t = v;
        for (k = m; k >= 1; k--) {
            long long sq = (long long)k * k;
            if (A393423_reach(k - 1, t - sq)) {
                t -= sq;
            } else {
                t += sq;
                pat |= (uint64_t)1 << (k - 1);
            }
        }
        items[nc].pat = pat;
        items[nc].v = v;
        nc++;
    }
    qsort(items, (size_t)nc, sizeof(A393423_item), A393423_cmp);
    for (v = 0; v < nc; v++) {
        A393423_push(items[v].v);
        A393423_seen[items[v].v] = 1;
    }
    free(items);
}

seq_t a(idx_t n)
{
    while ((idx_t)A393423_cnt <= n && A393423_rows < A393423_MAXM + 1) {
        A393423_rows++;
        A393423_row(A393423_rows);
    }
    if ((idx_t)A393423_cnt <= n) return (seq_t)0;
    return (seq_t)A393423_terms[n];
}
