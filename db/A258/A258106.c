/*
 * A258106  Number x such that sigma(x) = usigma(x) + (-1)sigma(x), where
 *          sigma(x) is the sum of divisors of x (A000203), usigma(x) is the
 *          sum of unitary divisors of x (A034448) and (-1)sigma(x) is defined
 *          in A049060.
 * https://oeis.org/A258106
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search, not a closed form. Write n = s*m, where s is the
 *            powerful part of n (primes with exponent >= 2) and m is the
 *            squarefree rest, gcd(s,m) = 1. Then sigma(n) = usigma(n) +
 *            (-1)sigma(n) becomes Product_{q|m} (q+1)/(q-1) = A049060(s) /
 *            (sigma(s) - usigma(s)). For every powerful s <= N, a DFS ov...
 * Range:     u8 none, u16 n <= 7, u32 n <= 450, u64 n <= 1000, u128 n <= 1000,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   is_prime_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>
#include "../utils/is_prime_u64.h"

typedef unsigned __int128 A258106_u128;

static uint64_t *A258106_pr = 0;
static size_t A258106_npr = 0;
static uint64_t *A258106_res = 0;
static size_t A258106_rcnt = 0, A258106_rcap = 0;
static uint64_t A258106_N = 0;
static uint64_t A258106_s = 1;

static A258106_u128 A258106_gcd(A258106_u128 x, A258106_u128 y)
{
    while (y) { A258106_u128 t = x % y; x = y; y = t; }
    return x;
}

static void A258106_push(uint64_t v)
{
    if (A258106_rcnt == A258106_rcap) {
        A258106_rcap = A258106_rcap ? A258106_rcap * 2 : 256;
        A258106_res = (uint64_t *)realloc(A258106_res, A258106_rcap * sizeof(uint64_t));
    }
    A258106_res[A258106_rcnt++] = v;
}

/* find squarefree m' (primes >= pmin, coprime to s, m' <= M) with prod (q+1)/(q-1) = a/b */
static void A258106_dfs(A258106_u128 a, A258106_u128 b, uint64_t pmin, uint64_t M, uint64_t m)
{
    if (a == b) { A258106_push(A258106_s * m); return; }
    if (a < b) return;
    A258106_u128 d = a - b;
    A258106_u128 qq = (a + b) / d;
    if ((a + b) % d == 0) {
        if (qq >= pmin && qq <= M) {
            uint64_t q0 = (uint64_t)qq;
            if (A258106_s % q0 != 0 && is_prime_u64(q0))
                A258106_push(A258106_s * m * q0);
        }
    }
    A258106_u128 qs = qq + 1;
    if (qs < pmin) qs = pmin;
    if (qs > M) return;
    uint64_t qstart = (uint64_t)qs;
    double lt = log1p((double)d / (double)b);
    size_t lo = 0, hi = A258106_npr;
    while (lo < hi) {
        size_t mid = (lo + hi) / 2;
        if (A258106_pr[mid] < qstart) lo = mid + 1; else hi = mid;
    }
    size_t i;
    for (i = lo; i < A258106_npr; i++) {
        uint64_t q = A258106_pr[i];
        if (q > M / (q + 1)) break;
        int k = 0;
        uint64_t pw = 1;
        while (pw <= M / q) { pw *= q; k++; }
        if ((double)k * log1p(2.0 / (double)(q - 1)) < lt * (1.0 - 1e-9)) break;
        if (A258106_s % q == 0) continue;
        A258106_u128 na = a * (A258106_u128)(q - 1);
        A258106_u128 nb = b * (A258106_u128)(q + 1);
        A258106_u128 g = A258106_gcd(na, nb);
        A258106_dfs(na / g, nb / g, q + 1, M / q, m * q);
    }
}

static void A258106_gen(size_t i0, uint64_t s, uint64_t sg, uint64_t us, uint64_t A)
{
    uint64_t N = A258106_N;
    size_t i;
    for (i = i0; i < A258106_npr; i++) {
        uint64_t p = A258106_pr[i];
        uint64_t lim = N / s;
        if (p > lim / p) break;
        uint64_t pe = p * p;
        uint64_t sp = 1 + p + p * p;
        while (pe <= lim) {
            uint64_t ns = s * pe;
            uint64_t nsg = sg * sp, nus = us * (pe + 1), nA = A * (sp - 2);
            if (nsg > nus) {
                A258106_u128 a = nA, b = nsg - nus;
                A258106_u128 g = A258106_gcd(a, b);
                A258106_s = ns;
                A258106_dfs(a / g, b / g, 2, N / ns, 1);
            }
            A258106_gen(i + 1, ns, nsg, nus, nA);
            if (pe > lim / p) break;
            pe *= p;
            sp += pe;
        }
    }
}

static int A258106_cmp(const void *x, const void *y)
{
    uint64_t u = *(const uint64_t *)x, v = *(const uint64_t *)y;
    return (u > v) - (u < v);
}

static void A258106_build(uint64_t N)
{
    A258106_N = N;
    A258106_rcnt = 0;
    uint64_t r = 1;
    while ((r + 1) * (r + 1) <= N) r++;
    r += 2;
    char *comp = (char *)calloc((size_t)r + 1, 1);
    free(A258106_pr);
    A258106_pr = (uint64_t *)malloc(((size_t)r + 1) * sizeof(uint64_t));
    A258106_npr = 0;
    uint64_t i, j;
    for (i = 2; i <= r; i++) {
        if (comp[i]) continue;
        A258106_pr[A258106_npr++] = i;
        for (j = i * i; j <= r; j += i) comp[j] = 1;
    }
    free(comp);
    A258106_gen(0, 1, 1, 1, 1);
    qsort(A258106_res, A258106_rcnt, sizeof(uint64_t), A258106_cmp);
}

seq_t a(idx_t n)
{
    if (A258106_N == 0) A258106_build((uint64_t)1 << 20);
    while (A258106_rcnt < (size_t)n) A258106_build(A258106_N * 4);
    return (seq_t)A258106_res[(size_t)n - 1];
}
