/*
 * A191659  First differences of A000219.
 * https://oeis.org/A191659
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000219(n+1) - A000219(n), where A000219 is the number of
 *            plane partitions: G.f. Product_{k>=1} 1/(1-x^k)^k, i.e. P(m) =
 *            (1/m)*Sum_{k=1..m} P(m-k)*sigma_2(k), P(0) = 1
 * Range:     u8 n <= 9, u16 n <= 20, u32 n <= 45, u64 n <= 45, u128 n <= 45,
 *            big any n
 * Validated: partial, pass, 46 terms through n = 45 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A000219_alloc_series(size_t sz)
{
    seq_t *p = mem_new(seq_t, sz);
    size_t i;
    for (i = 0; i < sz; i++) p[i] = 0;
    return p;
}

static int A000219_fixed_mode(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 200; i++) x = x * 2;
    return x == 0;
}

static uint64_t A000219_sigma2(uint64_t k)
{
    uint64_t s = 0, d;
    for (d = 1; d * d <= k; d++) {
        if (k % d == 0) {
            uint64_t e = k / d;
            s += d * d;
            if (e != d) s += e * e;
        }
    }
    return s;
}

#define A000219_FIX_N 400

static seq_t A000219_F[A000219_FIX_N + 1];
static int A000219_F_done = 0;

static seq_t *A000219_A = NULL;
static uint64_t *A000219_S2 = NULL;
static size_t A000219_cnt = 0;
static size_t A000219_cap = 0;

static void A000219_grow(size_t need)
{
    size_t cap = A000219_cap ? A000219_cap : 64;
    size_t i;
    seq_t *nA;
    uint64_t *nS;
    while (cap < need) cap *= 2;
    nA = A000219_alloc_series(cap);
    for (i = 0; i < A000219_cnt; i++) nA[i] = A000219_A[i];
    if (A000219_A) mem_free(A000219_A);
    nS = (uint64_t *)realloc(A000219_S2, cap * sizeof(uint64_t));
    for (i = A000219_cap; i < cap; i++) nS[i] = A000219_sigma2((uint64_t)i);
    A000219_A = nA;
    A000219_S2 = nS;
    A000219_cap = cap;
}

static seq_t A000219_a(idx_t n)
{
    size_t m, k;
    if (n <= A000219_FIX_N && A000219_fixed_mode()) {
        if (!A000219_F_done) {
            size_t j, r;
            A000219_F[0] = 1;
            for (k = 1; k <= A000219_FIX_N; k++)
                for (r = 0; r < k; r++)
                    for (j = k; j <= A000219_FIX_N; j++)
                        A000219_F[j] += A000219_F[j - k];
            A000219_F_done = 1;
        }
        return A000219_F[n];
    }
    if ((size_t)n + 1 > A000219_cap) A000219_grow((size_t)n + 1);
    for (m = A000219_cnt; m <= (size_t)n; m++) {
        if (m == 0) {
            A000219_A[0] = 1;
        } else {
            seq_t s = 0;
            for (k = 1; k <= m; k++)
                s += A000219_A[m - k] * (seq_t)A000219_S2[k];
            A000219_A[m] = s / (seq_t)m;
        }
        A000219_cnt = m + 1;
    }
    return A000219_A[n];
}

seq_t a(idx_t n)
{
    seq_t hi = A000219_a(n + 1);
    seq_t lo = A000219_a(n);
    return hi - lo;
}
