/*
 * A393040  Numbers k such that A276086(k) <= A348507(k).
 * https://oeis.org/A393040
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   search, not a closed form. a(n) = n-th k with A276086(k) <=
 *            A348507(k), where A276086(k) = Prod_i prime(i+1)^d_i over the
 *            primorial-base digits d_i of k, and A348507(k) = A003959(k) - k.
 *            For each primorial block [p_j#, p_{j+1}#), a DFS sets the digits
 *            from the top down, smallest first, so k comes...
 * Range:     u8 n <= 15, u16 n <= 263, u32 n <= 10535, u64 n <= 10535,
 *            u128 n <= 10535, big any n
 * Validated: full, pass, 10535 terms through n = 10535 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef unsigned __int128 u128_t;

static const uint32_t A393040_PR[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
static uint64_t A393040_PRIM[16];
static double A393040_LP[16];

static uint64_t *A393040_terms = NULL;
static size_t A393040_cnt = 0, A393040_cap = 0;

static double A393040_log2(double x)
{
    double r = 0.0, f = 1.0;
    int i;
    if (x <= 0.0) return -1e300;
    while (x >= 2.0) { x *= 0.5; r += 1.0; }
    while (x < 1.0) { x *= 2.0; r -= 1.0; }
    for (i = 0; i < 40; ++i) {
        x = x * x;
        f *= 0.5;
        if (x >= 2.0) { x *= 0.5; r += f; }
    }
    return r;
}

static void A393040_push(uint64_t k)
{
    if (A393040_cnt == A393040_cap) {
        A393040_cap = A393040_cap ? A393040_cap * 2 : 1024;
        A393040_terms = (uint64_t *)realloc(A393040_terms, A393040_cap * sizeof(uint64_t));
        if (!A393040_terms) abort();
    }
    A393040_terms[A393040_cnt++] = k;
}

/* test A + k <= A003959(k) */
static bool A393040_leaf(uint64_t k, u128_t A)
{
    uint64_t m = k;
    u128_t S = 1;
    int i;
    u128_t need = A + (u128_t)k;
    for (i = 0; i < 16; ++i) {
        uint64_t q = A393040_PR[i];
        while (m % q == 0) { m /= q; S *= (u128_t)(q + 1); }
    }
    if (m > 1) {
        /* cofactor has all prime factors >= 59: A003959(m) <= m*(60/59)^t */
        int t = 0;
        u128_t w = 59;
        double up, r = 1.0;
        while (w <= (u128_t)m) { ++t; w *= 59; }
        for (i = 0; i < t; ++i) r *= 60.0 / 59.0;
        up = (double)S * (double)m * r * (1.0 + 1e-9) + 4.0;
        if ((double)need > up) return false;
        {
            uint64_t q;
            for (q = 59; q * q <= m; q += 2) {
                if (m % q == 0) {
                    while (m % q == 0) { m /= q; S *= (u128_t)(q + 1); }
                }
            }
            if (m > 1) S *= (u128_t)(m + 1);
        }
    }
    return need <= S;
}

static void A393040_dfs(int i, int j, uint64_t v, u128_t A, double lA)
{
    const double L3 = 1.5849625007211562;
    uint64_t p, d;
    if (i < 0) {
        if (A393040_leaf(v, A)) A393040_push(v);
        return;
    }
    p = A393040_PR[i];
    for (d = (i == j ? 1 : 0); d < p; ++d) {
        uint64_t nv = v + d * A393040_PRIM[i];
        uint64_t kmax = nv + A393040_PRIM[i] - 1;
        double nlA = lA + (double)d * A393040_LP[i];
        u128_t nA;
        uint64_t e;
        if (nlA > L3 * A393040_log2((double)kmax) + 1e-6) continue;
        nA = A;
        for (e = 0; e < d; ++e) nA *= (u128_t)p;
        A393040_dfs(i - 1, j, nv, nA, nlA);
    }
}

seq_t a(idx_t n)
{
    static int init = 0;
    static int next_block = 0;
    if (!init) {
        int i;
        A393040_PRIM[0] = 1;
        for (i = 1; i < 16; ++i) A393040_PRIM[i] = A393040_PRIM[i - 1] * A393040_PR[i - 1];
        for (i = 0; i < 16; ++i) A393040_LP[i] = A393040_log2((double)A393040_PR[i]);
        init = 1;
    }
    while (A393040_cnt < (size_t)n && next_block < 15) {
        A393040_dfs(next_block, next_block, 0, 1, 0.0);
        ++next_block;
    }
    return (seq_t)A393040_terms[(size_t)n - 1];
}
