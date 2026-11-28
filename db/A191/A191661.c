/*
 * A191661  Third differences of A000219.
 * https://oeis.org/A191661
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = P(n+3) - 3*P(n+2) + 3*P(n+1) - P(n), where P = A000219
 *            (plane partitions), P(n) = (1/n)*Sum_{k=1..n} P(n-k)*sigma_2(k),
 *            P(0) = 1
 * Range:     i8 n <= 10, i16 n <= 22, i32 n <= 48, i64 n <= 48, i128 n <= 48,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 48 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A219_alloc_series(size_t sz)
{
    seq_t *p = mem_new(seq_t, sz);
    size_t i;
    for (i = 0; i < sz; i++) p[i] = 0;
    return p;
}

static int A219_fixed_mode(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 200; i++) x = x * 2;
    return x == 0;
}

static uint64_t A219_sigma2(uint64_t k)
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

#define A219_FIX_N 400

static seq_t A219_F[A219_FIX_N + 1];
static int A219_F_done = 0;

static seq_t *A219_A = NULL;
static uint64_t *A219_S2 = NULL;
static size_t A219_cnt = 0;
static size_t A219_cap = 0;

static void A219_grow(size_t need)
{
    size_t cap = A219_cap ? A219_cap : 64;
    size_t i;
    seq_t *nA;
    uint64_t *nS;
    while (cap < need) cap *= 2;
    nA = A219_alloc_series(cap);
    for (i = 0; i < A219_cnt; i++) nA[i] = A219_A[i];
    nS = (uint64_t *)realloc(A219_S2, cap * sizeof(uint64_t));
    for (i = A219_cap; i < cap; i++) nS[i] = A219_sigma2((uint64_t)i);
    A219_A = nA;
    A219_S2 = nS;
    A219_cap = cap;
}

static seq_t A000219_a(idx_t n)
{
    size_t m, k;
    if (n <= A219_FIX_N && A219_fixed_mode()) {
        if (!A219_F_done) {
            size_t j, r;
            A219_F[0] = 1;
            for (k = 1; k <= A219_FIX_N; k++)
                for (r = 0; r < k; r++)
                    for (j = k; j <= A219_FIX_N; j++)
                        A219_F[j] += A219_F[j - k];
            A219_F_done = 1;
        }
        return A219_F[n];
    }
    if ((size_t)n + 1 > A219_cap) A219_grow((size_t)n + 1);
    for (m = A219_cnt; m <= (size_t)n; m++) {
        if (m == 0) {
            A219_A[0] = 1;
        } else {
            seq_t s = 0;
            for (k = 1; k <= m; k++)
                s += A219_A[m - k] * (seq_t)A219_S2[k];
            A219_A[m] = s / (seq_t)m;
        }
        A219_cnt = m + 1;
    }
    return A219_A[n];
}

seq_t a(idx_t n)
{
    seq_t p0 = A000219_a(n);
    seq_t p1 = A000219_a(n + 1);
    seq_t p2 = A000219_a(n + 2);
    seq_t p3 = A000219_a(n + 3);
    return p3 - 3 * p2 + 3 * p1 - p0;
}
