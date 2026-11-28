/*
 * A050322  Number of factorizations indexed by prime signatures:
 *          A001055(A025487).
 * https://oeis.org/A050322
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001055(A025487(n)): the number of multiplicative
 *            partitions of the n-th product of primorials, computed from its
 *            prime signature (exponents e_1>=e_2>=...) by a knapsack count of
 *            multisets of nonzero exponent vectors summing to e. A025487
 *            terms are found by enumerating non-increasing signa...
 * Range:     u8 n <= 56, u16 n <= 390, u32 n <= 5000, u64 n <= 5000,
 *            u128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stddef.h>
#include "../utils/mem.h"

#define A050322_MAXP 40

typedef struct {
    long double lg;
    unsigned char e[A050322_MAXP];
    unsigned char len;
} A050322_Sig;

static A050322_Sig *A050322_list = NULL;
static size_t A050322_cnt = 0, A050322_cap = 0;
static long double A050322_lp[A050322_MAXP];
static int A050322_lpinit = 0;
static unsigned char A050322_cur[A050322_MAXP];
static long double A050322_L;

static void A050322_initlp(void)
{
    int found = 0, c = 2, i;
    while (found < A050322_MAXP) {
        bool pr = true;
        for (i = 2; i * i <= c; i++) if (c % i == 0) { pr = false; break; }
        if (pr) {
            /* log via series: ln(c) using atanh-based computation */
            long double x = (long double)c, r = 0.0L;
            int k = 0;
            /* reduce: x = m * 2^k with m in [0.75,1.5) */
            while (x >= 1.5L) { x /= 2.0L; k++; }
            {
                long double y = (x - 1.0L) / (x + 1.0L), y2 = y * y, t = y, s = 0.0L;
                int j;
                for (j = 1; j < 60; j += 2) { s += t / (long double)j; t *= y2; }
                r = 2.0L * s;
            }
            r += (long double)k * 0.693147180559945309417232121458176568L;
            A050322_lp[found++] = r;
        }
        c++;
    }
}

static void A050322_node(int pos, int maxe, long double acc)
{
    int e;
    if (A050322_cnt >= A050322_cap) {
        A050322_cap = A050322_cap ? A050322_cap * 2 : 1024;
        A050322_list = (A050322_Sig *)realloc(A050322_list, A050322_cap * sizeof(A050322_Sig));
    }
    {
        A050322_Sig *s = &A050322_list[A050322_cnt++];
        int i;
        s->lg = acc;
        s->len = (unsigned char)pos;
        for (i = 0; i < A050322_MAXP; i++) s->e[i] = (i < pos) ? A050322_cur[i] : 0;
    }
    if (pos >= A050322_MAXP) return;
    for (e = 1; e <= maxe; e++) {
        long double na = acc + (long double)e * A050322_lp[pos];
        if (na > A050322_L) break;
        A050322_cur[pos] = (unsigned char)e;
        A050322_node(pos + 1, e, na);
    }
}

static int A050322_cmp(const void *a, const void *b)
{
    long double x = ((const A050322_Sig *)a)->lg, y = ((const A050322_Sig *)b)->lg;
    return (x > y) - (x < y);
}

static void A050322_ensure(idx_t n)
{
    if (!A050322_lpinit) { A050322_initlp(); A050322_lpinit = 1; }
    if ((idx_t)A050322_cnt >= n && A050322_cnt > 0) return;
    if (A050322_L < 10.0L) A050322_L = 10.0L;
    for (;;) {
        A050322_cnt = 0;
        A050322_node(0, 250, 0.0L);
        if ((idx_t)A050322_cnt >= n) break;
        A050322_L *= 1.3L;
    }
    qsort(A050322_list, A050322_cnt, sizeof(A050322_Sig), A050322_cmp);
}

static seq_t A050322_count(const unsigned char *e, int k)
{
    size_t w[A050322_MAXP], total = 1, vidx = 0;
    int vd[A050322_MAXP], td[A050322_MAXP];
    int i;
    seq_t *dp;
    seq_t res;
    if (k == 0) return 1;
    for (i = 0; i < k; i++) { w[i] = total; total *= (size_t)e[i] + 1; vd[i] = 0; }
    dp = mem_new(seq_t, total);
    dp[0] = 1;
    for (;;) {
        /* advance v odometer */
        for (i = 0; i < k; i++) {
            if (vd[i] < (int)e[i]) { vd[i]++; vidx += w[i]; break; }
            vidx -= (size_t)vd[i] * w[i];
            vd[i] = 0;
        }
        if (i == k) break;
        {
            size_t tidx = 0;
            for (i = 0; i < k; i++) td[i] = 0;
            for (;;) {
                dp[vidx + tidx] += dp[tidx];
                for (i = 0; i < k; i++) {
                    if (td[i] < (int)e[i] - vd[i]) { td[i]++; tidx += w[i]; break; }
                    tidx -= (size_t)td[i] * w[i];
                    td[i] = 0;
                }
                if (i == k) break;
            }
        }
    }
    res = dp[total - 1];
    mem_free(dp);
    return res;
}

seq_t a(idx_t n)
{
    A050322_Sig *s;
    A050322_ensure(n);
    s = &A050322_list[n - 1];
    return A050322_count(s->e, s->len);
}
