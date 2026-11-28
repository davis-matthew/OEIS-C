/*
 * A222089  Where records occur in A222084.
 * https://oeis.org/A222089
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that tau#(k) > tau#(j) for all j < k, where
 *            tau#(k) = A222084(k) = #{d | k : d <= max prime power of k};
 *            computed by enumerating numbers built from an initial segment of
 *            the primes (search with growing limit), sorting them and
 *            scanning for records
 * Range:     u8 n <= 9, u16 n <= 23, u32 n <= 39, u64 n <= 39, u128 n <= 39,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 39 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>

typedef struct { uint64_t n; uint64_t t; } A222089_cand;

static const uint64_t A222089_P[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};

static A222089_cand *A222089_buf = NULL;
static size_t A222089_cnt = 0, A222089_cap = 0;
static uint64_t A222089_lim_cur;
static int A222089_ex[16];
static int A222089_np;
static uint64_t A222089_maxP;

static uint64_t A222089_count(int i, uint64_t prod)
{
    if (i == A222089_np) return 1;
    uint64_t res = 0, cur = prod;
    for (int k = 0; k <= A222089_ex[i]; ++k) {
        if (cur > A222089_maxP) break;
        res += A222089_count(i + 1, cur);
        if (k == A222089_ex[i]) break;
        cur *= A222089_P[i];
    }
    return res;
}

static void A222089_add(uint64_t n, int np)
{
    A222089_np = np;
    uint64_t mp = 1;
    for (int i = 0; i < np; ++i) {
        uint64_t pw = 1;
        for (int k = 0; k < A222089_ex[i]; ++k) pw *= A222089_P[i];
        if (pw > mp) mp = pw;
    }
    A222089_maxP = mp;
    uint64_t t = A222089_count(0, 1);
    if (A222089_cnt == A222089_cap) {
        size_t nc = A222089_cap ? A222089_cap * 2 : 1024;
        A222089_cand *nb = (A222089_cand*)realloc(A222089_buf, nc * sizeof(A222089_cand));
        if (!nb) return;
        A222089_buf = nb; A222089_cap = nc;
    }
    A222089_buf[A222089_cnt].n = n;
    A222089_buf[A222089_cnt].t = t;
    ++A222089_cnt;
}

static void A222089_rec(int i, uint64_t cur)
{
    A222089_add(cur, i);
    if (i >= 16) return;
    uint64_t p = A222089_P[i];
    uint64_t c = cur;
    for (int e = 1; ; ++e) {
        if (c > A222089_lim_cur / p) break;
        c *= p;
        A222089_ex[i] = e;
        A222089_rec(i + 1, c);
    }
}

static int A222089_cmp(const void *x, const void *y)
{
    uint64_t a = ((const A222089_cand*)x)->n, b = ((const A222089_cand*)y)->n;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static uint64_t A222089_rn[256];
static size_t A222089_nrec = 0;
static uint64_t A222089_done_lim = 0;

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    uint64_t L = A222089_done_lim ? A222089_done_lim : ((uint64_t)1 << 12);
    while (A222089_nrec < (size_t)n || A222089_done_lim == 0) {
        if (A222089_done_lim != 0) {
            if (L >= ((uint64_t)1 << 60)) return 0;
            L *= 8;
        }
        A222089_cnt = 0;
        A222089_lim_cur = L;
        A222089_rec(0, 1);
        qsort(A222089_buf, A222089_cnt, sizeof(A222089_cand), A222089_cmp);
        uint64_t best = 0;
        A222089_nrec = 0;
        for (size_t j = 0; j < A222089_cnt; ++j) {
            if (A222089_buf[j].t > best) {
                best = A222089_buf[j].t;
                if (A222089_nrec < 256) A222089_rn[A222089_nrec++] = A222089_buf[j].n;
            }
        }
        A222089_done_lim = L;
        if (A222089_nrec >= (size_t)n) break;
    }
    if ((size_t)n > A222089_nrec) return 0;
    return (seq_t)A222089_rn[n - 1];
}
