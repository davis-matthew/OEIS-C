/*
 * A191660  Second differences of A000219.
 * https://oeis.org/A191660
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A000219(n+2) - 2*A000219(n+1) + A000219(n), where
 *            A000219(m) = (1/m)*Sum_{k=1..m} A000219(m-k)*sigma_2(k),
 *            A000219(0) = 1
 * Range:     u8 n <= 9, u16 n <= 22, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 47 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *pp_alloc_series(size_t sz)
{
    seq_t *p = mem_new(seq_t, sz);
    size_t i;
    for (i = 0; i < sz; i++) p[i] = 0;
    return p;
}

static int pp_fixed_mode(void)
{
    seq_t x = 1;
    int i;
    for (i = 0; i < 200; i++) x = x * 2;
    return x == 0;
}

static uint64_t pp_sigma2(uint64_t k)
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

#define PP_FIX_N 400

static seq_t pp_F[PP_FIX_N + 1];
static int pp_F_done = 0;

static seq_t *pp_A = NULL;
static uint64_t *pp_S2 = NULL;
static size_t pp_A_cnt = 0;
static size_t pp_A_cap = 0;

static void pp_grow(size_t need)
{
    size_t cap = pp_A_cap ? pp_A_cap : 64;
    size_t i;
    seq_t *nA;
    uint64_t *nS;
    while (cap < need) cap *= 2;
    nA = pp_alloc_series(cap);
    for (i = 0; i < pp_A_cnt; i++) nA[i] = pp_A[i];
    nS = (uint64_t *)realloc(pp_S2, cap * sizeof(uint64_t));
    for (i = pp_A_cap; i < cap; i++) nS[i] = pp_sigma2((uint64_t)i);
    pp_A = nA;
    pp_S2 = nS;
    pp_A_cap = cap;
}

static seq_t A000219_a(idx_t n)
{
    size_t m, k;
    if (n <= PP_FIX_N && pp_fixed_mode()) {
        if (!pp_F_done) {
            size_t j, r;
            pp_F[0] = 1;
            for (k = 1; k <= PP_FIX_N; k++)
                for (r = 0; r < k; r++)
                    for (j = k; j <= PP_FIX_N; j++)
                        pp_F[j] += pp_F[j - k];
            pp_F_done = 1;
        }
        return pp_F[n];
    }
    if ((size_t)n + 1 > pp_A_cap) pp_grow((size_t)n + 1);
    for (m = pp_A_cnt; m <= (size_t)n; m++) {
        if (m == 0) {
            pp_A[0] = 1;
        } else {
            seq_t s = 0;
            for (k = 1; k <= m; k++)
                s += pp_A[m - k] * (seq_t)pp_S2[k];
            pp_A[m] = s / (seq_t)m;
        }
        pp_A_cnt = m + 1;
    }
    return pp_A[n];
}

seq_t a(idx_t n)
{
    seq_t p0 = A000219_a(n);
    seq_t p1 = A000219_a(n + 1);
    seq_t p2 = A000219_a(n + 2);
    return (p2 + p0) - p1 - p1;
}
