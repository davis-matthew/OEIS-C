/*
 * A389297  Exponential deficient numbers that have at least one exponential
 *          abundant divisor.
 * https://oeis.org/A389297
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   k is a term iff its powerful part s (product of p^e || k with e
 *            >= 2) satisfies esigma(s) < 2*s and Product_{p | s} (1+1/p) > 2
 *            (both conditions depend only on s). Search: list every such s <=
 *            L by DFS over prime powers, then add all k = s*m with m
 *            squarefree and coprime to s, sort, and double L...
 * Range:     u8 none, u16 n <= 81, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   gcd_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/gcd_u64.h"

static uint64_t *A389297_terms = NULL;
static size_t A389297_cnt = 0;

static uint64_t *A389297_pr = NULL;
static size_t A389297_npr = 0;
static uint64_t *A389297_good = NULL;
static size_t A389297_ngood = 0, A389297_capgood = 0;
static uint64_t A389297_L = 0;

static void A389297_push_good(uint64_t s)
{
    if (A389297_ngood == A389297_capgood) {
        A389297_capgood = A389297_capgood ? 2 * A389297_capgood : 1024;
        A389297_good = (uint64_t *)realloc(A389297_good, A389297_capgood * sizeof(uint64_t));
        if (!A389297_good) abort();
    }
    A389297_good[A389297_ngood++] = s;
}

static void A389297_dfs(size_t idx, uint64_t s, unsigned __int128 esig,
                        unsigned __int128 num, unsigned __int128 den)
{
    size_t i;
    if (s > 1 && num > 2 * den && esig < (unsigned __int128)2 * s)
        A389297_push_good(s);
    for (i = idx; i < A389297_npr; i++) {
        uint64_t p = A389297_pr[i];
        uint64_t lim = A389297_L / s;
        uint64_t pe;
        int e;
        if (p * p > lim) break;
        pe = p * p;
        e = 2;
        while (pe <= lim) {
            unsigned __int128 part = 0, pw = 1;
            int d;
            for (d = 1; d <= e; d++) {
                pw *= p;
                if (e % d == 0) part += pw;
            }
            A389297_dfs(i + 1, s * pe, esig * part, num * (p + 1), den * p);
            if (pe > lim / p) break;
            pe *= p;
            e++;
        }
    }
}

static int A389297_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static void A389297_build(uint64_t L)
{
    uint64_t r, i, j, minGood, M;
    char *comp, *sqf;
    size_t cap = 0, g;

    A389297_L = L;
    /* primes up to sqrt(L) */
    r = 1;
    while ((r + 1) * (r + 1) <= L) r++;
    comp = (char *)calloc((size_t)r + 2, 1);
    if (!comp) abort();
    free(A389297_pr);
    A389297_pr = (uint64_t *)malloc(((size_t)r + 2) * sizeof(uint64_t));
    if (!A389297_pr) abort();
    A389297_npr = 0;
    for (i = 2; i <= r; i++) {
        if (comp[i]) continue;
        A389297_pr[A389297_npr++] = i;
        for (j = i * i; j <= r; j += i) comp[j] = 1;
    }
    free(comp);

    A389297_ngood = 0;
    A389297_dfs(0, 1, 1, 1, 1);

    minGood = L + 1;
    for (g = 0; g < A389297_ngood; g++)
        if (A389297_good[g] < minGood) minGood = A389297_good[g];

    free(A389297_terms);
    A389297_terms = NULL;
    A389297_cnt = 0;
    if (A389297_ngood == 0) return;

    M = L / minGood;
    sqf = (char *)malloc((size_t)M + 1);
    if (!sqf) abort();
    for (i = 0; i <= M; i++) sqf[i] = 1;
    for (g = 0; g < A389297_npr; g++) {
        uint64_t q = A389297_pr[g] * A389297_pr[g];
        if (q > M) break;
        for (j = q; j <= M; j += q) sqf[j] = 0;
    }

    for (g = 0; g < A389297_ngood; g++) {
        uint64_t s = A389297_good[g];
        uint64_t mm = L / s, m;
        for (m = 1; m <= mm; m++) {
            if (!sqf[m] || gcd_u64(m, s) != 1) continue;
            if (A389297_cnt == cap) {
                cap = cap ? 2 * cap : 4096;
                A389297_terms = (uint64_t *)realloc(A389297_terms, cap * sizeof(uint64_t));
                if (!A389297_terms) abort();
            }
            A389297_terms[A389297_cnt++] = s * m;
        }
    }
    free(sqf);
    qsort(A389297_terms, A389297_cnt, sizeof(uint64_t), A389297_cmp);
}

seq_t a(idx_t n)
{
    uint64_t L;
    if (n < 1) return (seq_t)0;
    if (A389297_cnt >= (size_t)n) return (seq_t)A389297_terms[n - 1];
    L = A389297_L ? A389297_L : ((uint64_t)1 << 15);
    do {
        L *= 2;
        A389297_build(L);
    } while (A389297_cnt < (size_t)n);
    return (seq_t)A389297_terms[n - 1];
}
