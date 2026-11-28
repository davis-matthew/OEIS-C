/*
 * A324541  Numbers that occur in range of A324580.
 * https://oeis.org/A324541
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(0) = 0; a(n) = n-th smallest distinct value of m*A276086(m), m
 *            >= 1 (found by a pruned search over primorial-base digits of m,
 *            raising a bound X until enough values are found)
 * Range:     u8 n <= 9, u16 n <= 69, u32 n <= 702, u64 n <= 702,
 *            u128 n <= 702, big any n
 * Validated: full, pass, 703 terms through n = 702 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>

typedef unsigned __int128 A324541_u128;

static const unsigned A324541_pr[32] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,
                                        59,61,67,71,73,79,83,89,97,101,103,107,109,113,127,131};

static A324541_u128 *A324541_buf = NULL;
static size_t A324541_len = 0, A324541_cap = 0;

static void A324541_push(A324541_u128 v)
{
    if (A324541_len == A324541_cap) {
        A324541_cap = A324541_cap ? A324541_cap * 2 : 1024;
        A324541_buf = (A324541_u128 *)realloc(A324541_buf, A324541_cap * sizeof(A324541_u128));
        if (!A324541_buf) abort();
    }
    A324541_buf[A324541_len++] = v;
}

/* returns true and sets *r if a*b <= X */
static bool A324541_mul(A324541_u128 a, A324541_u128 b, A324541_u128 X, A324541_u128 *r)
{
    if (b != 0 && a > X / b) return false;
    *r = a * b;
    return *r <= X;
}

/* Digits below position k are fixed: m (value), A (partial A276086), P = primorial(k). */
static void A324541_dfs(int k, A324541_u128 P, A324541_u128 m, A324541_u128 A, A324541_u128 X)
{
    if (k >= 32) return;
    A324541_u128 p = A324541_pr[k];
    A324541_u128 Pn;
    bool canNext = A324541_mul(P, p, X, &Pn);
    A324541_u128 m2 = m, A2 = A;
    for (unsigned d = 0; d < A324541_pr[k]; ++d) {
        if (d > 0) {
            m2 += P;
            if (m2 > X) break;
            if (!A324541_mul(A2, p, X, &A2)) break;
            A324541_u128 v;
            if (!A324541_mul(m2, A2, X, &v)) break;
            A324541_push(v);
        }
        if (canNext && k + 1 < 32) {
            /* smallest extension: add Pn to m and multiply A by next prime */
            A324541_u128 mm = m2 + Pn, t, t2;
            if (mm <= X && A324541_mul(mm, A2, X, &t) &&
                A324541_mul(t, (A324541_u128)A324541_pr[k + 1], X, &t2))
                A324541_dfs(k + 1, Pn, m2, A2, X);
        }
    }
}

static int A324541_cmp(const void *x, const void *y)
{
    A324541_u128 u = *(const A324541_u128 *)x, v = *(const A324541_u128 *)y;
    return (u > v) - (u < v);
}

static A324541_u128 *A324541_cache = NULL;
static size_t A324541_count = 0;

static seq_t A324541_to_seq(A324541_u128 v)
{
    uint64_t hi = (uint64_t)(v >> 64), lo = (uint64_t)v;
    seq_t r = (seq_t)hi;
    r <<= 32;
    r <<= 32;
    r += (seq_t)lo;
    return r;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    uint64_t N = (uint64_t)n;
    if (A324541_cache && (uint64_t)A324541_count >= N)
        return A324541_to_seq(A324541_cache[N - 1]);

    A324541_u128 X = (A324541_u128)1 << 16;
    for (;;) {
        A324541_len = 0;
        A324541_dfs(0, 1, 0, 1, X);
        qsort(A324541_buf, A324541_len, sizeof(A324541_u128), A324541_cmp);
        size_t u = 0;
        for (size_t i = 0; i < A324541_len; ++i)
            if (u == 0 || A324541_buf[i] != A324541_buf[u - 1]) A324541_buf[u++] = A324541_buf[i];
        if ((uint64_t)u >= N || X >= ((A324541_u128)1 << 120)) {
            A324541_u128 *c = (A324541_u128 *)malloc((u ? u : 1) * sizeof(A324541_u128));
            if (!c) abort();
            for (size_t i = 0; i < u; ++i) c[i] = A324541_buf[i];
            free(A324541_cache);
            A324541_cache = c;
            A324541_count = u;
            if ((uint64_t)u >= N) return A324541_to_seq(c[N - 1]);
            return (seq_t)0;
        }
        X <<= 4;
    }
}
