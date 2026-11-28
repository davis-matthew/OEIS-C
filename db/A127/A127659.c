/*
 * A127659  Exponential amicable numbers.
 * https://oeis.org/A127659
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search. Write n = u*v, where u is the powerful part of n and v
 *            is the * squarefree part, coprime to u. Then s(n) = A126164(n) =
 *            v*(esigma(u)-u). * If a squarefree t is coprime to n0*k0, then
 *            (n0*t, k0*t) is an amicable pair * exactly when (n0, k0) is one.
 *            So every term is n0*t, where n0 = u*v wit...
 * Range:     u8 none, u16 none, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   factor_u64, gcd_u64, is_squarefree_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/factor_u64.h"
#include "../utils/gcd_u64.h"
#include "../utils/is_squarefree_u64.h"

static uint64_t A127659_esigma(uint64_t n)
{
    uint64_t pr[20], ex[20];
    size_t cnt = 0;
    if (n <= 1) return n;
    factor_u64(n, pr, ex, &cnt);
    uint64_t sg = 1;
    for (size_t i = 0; i < cnt; ++i) {
        uint64_t sum = 0, pw = 1;
        for (uint64_t d = 1; d <= ex[i]; ++d) {
            pw *= pr[i];
            if (ex[i] % d == 0) sum += pw;
        }
        sg *= sum;
    }
    return sg;
}

static uint64_t *A127659_terms = NULL;
static size_t A127659_cnt = 0, A127659_cap = 0;
static uint64_t A127659_L = 0;
static uint32_t *A127659_pr = NULL;
static size_t A127659_npr = 0;

static void A127659_push(uint64_t x)
{
    if (A127659_cnt == A127659_cap) {
        A127659_cap = A127659_cap ? A127659_cap * 2 : 1024;
        A127659_terms = (uint64_t *)realloc(A127659_terms, A127659_cap * sizeof(uint64_t));
    }
    A127659_terms[A127659_cnt++] = x;
}

static void A127659_handle(uint64_t u, uint64_t v, uint64_t D)
{
    uint64_t L = A127659_L;
    uint64_t n0 = u * v;
    if (D > UINT64_MAX / 16 / v) return;
    uint64_t k0 = v * D;
    if (k0 == n0) return;
    uint64_t ek = A127659_esigma(k0);
    if (ek <= k0 || ek - k0 != n0) return;
    uint64_t tmax = L / n0;
    for (uint64_t t = 1; t <= tmax; ++t) {
        if (t > 1) {
            if (!is_squarefree_u64(t)) continue;
            if (gcd_u64(t, n0) != 1 || gcd_u64(t, k0) != 1) continue;
        }
        A127659_push(n0 * t);
    }
}

static void A127659_subsets(uint64_t u, uint64_t v, uint64_t D,
                            const uint64_t *P, size_t np, size_t j)
{
    A127659_handle(u, v, D);
    for (size_t jj = j; jj < np; ++jj) {
        if (u * v > A127659_L / P[jj]) continue;
        A127659_subsets(u, v * P[jj], D, P, np, jj + 1);
    }
}

static void A127659_process(uint64_t u, uint64_t es)
{
    uint64_t D = es - u;
    uint64_t pr[20], ex[20], P[20];
    size_t cnt = 0, np = 0;
    factor_u64(D, pr, ex, &cnt);
    for (size_t i = 0; i < cnt; ++i)
        if (u % pr[i] != 0) P[np++] = pr[i];
    A127659_subsets(u, 1, D, P, np, 0);
}

static void A127659_dfs(size_t idx, uint64_t u, uint64_t es)
{
    uint64_t L = A127659_L;
    if (u > 1) A127659_process(u, es);
    for (size_t i = idx; i < A127659_npr; ++i) {
        uint64_t p = A127659_pr[i];
        uint64_t lim = L / u;
        if (p * p > lim) break;
        uint64_t pe = p * p;
        uint64_t e = 2;
        while (pe <= lim) {
            uint64_t sum = 0, pw = 1;
            for (uint64_t d = 1; d <= e; ++d) {
                pw *= p;
                if (e % d == 0) sum += pw;
            }
            A127659_dfs(i + 1, u * pe, es * sum);
            if (pe > lim / p) break;
            pe *= p;
            ++e;
        }
    }
}

static int A127659_cmp(const void *x, const void *y)
{
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return (a > b) - (a < b);
}

static void A127659_compute(uint64_t L)
{
    A127659_L = L;
    A127659_cnt = 0;
    uint64_t s = 1;
    while ((s + 1) * (s + 1) <= L) ++s;
    uint64_t lim = s + 2;
    unsigned char *c = (unsigned char *)calloc(lim + 1, 1);
    free(A127659_pr);
    A127659_pr = (uint32_t *)malloc(sizeof(uint32_t) * (lim + 1));
    A127659_npr = 0;
    for (uint64_t i = 2; i <= lim; ++i) {
        if (!c[i]) {
            A127659_pr[A127659_npr++] = (uint32_t)i;
            for (uint64_t j = i * i; j <= lim; j += i) c[j] = 1;
        }
    }
    free(c);
    A127659_dfs(0, 1, 1);
    qsort(A127659_terms, A127659_cnt, sizeof(uint64_t), A127659_cmp);
    size_t w = 0;
    for (size_t i = 0; i < A127659_cnt; ++i)
        if (w == 0 || A127659_terms[w - 1] != A127659_terms[i])
            A127659_terms[w++] = A127659_terms[i];
    A127659_cnt = w;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (A127659_L == 0) A127659_compute((uint64_t)1 << 22);
    while (A127659_cnt < (size_t)n) A127659_compute(A127659_L * 2);
    return (seq_t)A127659_terms[n - 1];
}
