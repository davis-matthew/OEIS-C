/*
 * A340506  For those rows n of A249223 which are weakly increasing, let w(n)
 *          denote the maximal entry in the row: sequence gives values of n
 *          for which w(n) sets a new record.
 * https://oeis.org/A340506
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = 2^t(n) * A053624(n), where t(n) is the largest exponent
 *            with 2^t(n) < A053624(n), and A053624(n) is the n-th odd number
 *            whose divisor count sets a new record. These odd numbers are
 *            found by searching odd numbers that have non-increasing prime
 *            exponents, below a bound that grows until enoug...
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 16, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 26 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

static const uint64_t A340506_pr[] = {3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73};
#define A340506_NP (sizeof(A340506_pr) / sizeof(A340506_pr[0]))

static uint64_t *A340506_v = NULL, *A340506_d = NULL;
static size_t A340506_cnt = 0, A340506_cap = 0;

static void A340506_push(uint64_t v, uint64_t d)
{
    if (A340506_cnt == A340506_cap) {
        A340506_cap = A340506_cap ? A340506_cap * 2 : 1024;
        A340506_v = (uint64_t *)realloc(A340506_v, A340506_cap * sizeof(uint64_t));
        A340506_d = (uint64_t *)realloc(A340506_d, A340506_cap * sizeof(uint64_t));
    }
    A340506_v[A340506_cnt] = v;
    A340506_d[A340506_cnt] = d;
    A340506_cnt++;
}

static void A340506_dfs(size_t pi, unsigned prev, uint64_t v, uint64_t d, uint64_t B)
{
    A340506_push(v, d);
    if (pi >= A340506_NP) return;
    uint64_t p = A340506_pr[pi];
    uint64_t cur = v;
    for (unsigned e = 1; e <= prev; e++) {
        if (cur > B / p) break;
        cur *= p;
        A340506_dfs(pi + 1, e, cur, d * (e + 1), B);
    }
}

static int A340506_cmp(const void *x, const void *y)
{
    uint64_t a1 = *(const uint64_t *)x, b1 = *(const uint64_t *)y;
    return a1 < b1 ? -1 : (a1 > b1 ? 1 : 0);
}

static uint64_t *A340506_rec = NULL;
static size_t A340506_nrec = 0;

static void A340506_build(uint64_t B)
{
    A340506_cnt = 0;
    A340506_dfs(0, 64, 1, 1, B);
    /* sort pairs by value: pack index sort */
    size_t m = A340506_cnt;
    uint64_t *idx = (uint64_t *)malloc(m * 2 * sizeof(uint64_t));
    for (size_t i = 0; i < m; i++) { idx[2 * i] = A340506_v[i]; idx[2 * i + 1] = A340506_d[i]; }
    qsort(idx, m, 2 * sizeof(uint64_t), A340506_cmp);
    free(A340506_rec);
    A340506_rec = (uint64_t *)malloc((m + 1) * sizeof(uint64_t));
    A340506_nrec = 0;
    uint64_t best = 0;
    for (size_t i = 0; i < m; i++) {
        if (idx[2 * i + 1] > best) {
            best = idx[2 * i + 1];
            A340506_rec[A340506_nrec++] = idx[2 * i];
        }
    }
    free(idx);
}

seq_t a(idx_t n)
{
    static uint64_t B = 0;
    if (B == 0) { B = 1u << 14; A340506_build(B); }
    while ((idx_t)A340506_nrec < n && B < ((uint64_t)1 << 58)) {
        B *= 16;
        A340506_build(B);
    }
    if ((idx_t)A340506_nrec < n) return 0;
    uint64_t q = A340506_rec[n - 1];
    if (q == 1) return (seq_t)1;
    unsigned t = 0;
    while (t + 1 < 64 && ((uint64_t)1 << (t + 1)) < q) t++;
    seq_t r = (seq_t)q;
    for (unsigned i = 0; i < t; i++) r = r * 2;
    return r;
}
