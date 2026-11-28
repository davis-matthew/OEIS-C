/*
 * A364495  Odd numbers k such that k divides A163511(k).
 * https://oeis.org/A364495
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th odd k such that k divides A163511(k). Search, one
 *            bit length at a time: if r = A000120(k), A163511(k) only has the
 *            primes p(2)..p(r) once k is odd, so only odd p(B)-smooth k < 2^B
 *            are generated (by DFS) and then checked against A163511(k)
 * Range:     u8 n <= 4, u16 n <= 16, u32 n <= 801, u64 n <= 801,
 *            u128 n <= 801, big any n
 * Validated: full, pass, 801 terms through n = 801 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

static const unsigned A364495_pr[64] = {
    2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61,67,71,73,79,83,89,97,
    101,103,107,109,113,127,131,137,139,149,151,157,163,167,173,179,181,191,
    193,197,199,211,223,227,229,233,239,241,251,257,263,269,271,277,281,283,
    293,307,311
};

/* does odd k divide A163511(k)? */
static int A364495_ok(uint64_t k)
{
    int ex[66];
    int r = 0;
    int prev = -1;
    int pos = 0;
    uint64_t t = k;
    while (t) {
        if (t & 1) {
            r++;
            ex[r] = pos - prev - 1;
            prev = pos;
        }
        pos++;
        t >>= 1;
    }
    ex[r] += 1;
    uint64_t m = k;
    for (int i = 2; i <= r && m > 1; i++) {
        uint64_t p = A364495_pr[i - 1];
        int v = 0;
        while (m % p == 0) {
            m /= p;
            v++;
        }
        if (v > ex[i]) return 0;
    }
    return m == 1;
}

static uint64_t *A364495_blk = 0;
static size_t A364495_bcnt = 0;
static size_t A364495_bcap = 0;

static void A364495_push(uint64_t k)
{
    if (A364495_bcnt == A364495_bcap) {
        size_t nc = A364495_bcap ? A364495_bcap * 2 : 1024;
        A364495_blk = (uint64_t *)realloc(A364495_blk, nc * sizeof(uint64_t));
        A364495_bcap = nc;
    }
    A364495_blk[A364495_bcnt++] = k;
}

/* enumerate odd smooth numbers cur * (primes with index >= start, <= maxi) below hi */
static void A364495_dfs(int start, int maxi, uint64_t cur, uint64_t lo, uint64_t hi)
{
    if (cur >= lo && A364495_ok(cur)) A364495_push(cur);
    for (int j = start; j <= maxi; j++) {
        uint64_t p = A364495_pr[j];
        if (cur > (hi - 1) / p) break;
        A364495_dfs(j, maxi, cur * p, lo, hi);
    }
}

static int A364495_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static uint64_t *A364495_terms = 0;
static size_t A364495_cnt = 0;
static size_t A364495_cap = 0;
static int A364495_B = 0;   /* bit lengths 1..B are done */

seq_t a(idx_t n)
{
    while (A364495_cnt < (size_t)n && A364495_B < 63) {
        int B = ++A364495_B;
        uint64_t lo = (uint64_t)1 << (B - 1);
        uint64_t hi = (uint64_t)1 << B;
        int maxi = B - 1;           /* primes p(2)..p(B), 0-based indices 1..B-1 */
        if (maxi > 63) maxi = 63;
        A364495_bcnt = 0;
        A364495_dfs(1, maxi, 1, lo, hi);
        if (A364495_bcnt > 1)
            qsort(A364495_blk, A364495_bcnt, sizeof(uint64_t), A364495_cmp);
        for (size_t i = 0; i < A364495_bcnt; i++) {
            if (A364495_cnt == A364495_cap) {
                size_t nc = A364495_cap ? A364495_cap * 2 : 1024;
                A364495_terms = (uint64_t *)realloc(A364495_terms, nc * sizeof(uint64_t));
                A364495_cap = nc;
            }
            A364495_terms[A364495_cnt++] = A364495_blk[i];
        }
    }
    if ((size_t)n > A364495_cnt || n == 0) return (seq_t)0;
    return (seq_t)A364495_terms[(size_t)n - 1];
}
