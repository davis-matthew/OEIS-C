/*
 * A291833  Records transform of A252665.
 * https://oeis.org/A291833
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th strict record of A252665(k), k=1,2,... (A252665(k) =
 *            number of ways to write k as a product of 5 factors in
 *            non-decreasing order). Computed by search: A252665 depends only
 *            on the prime signature, so records occur at products of
 *            primorials (A025487); enumerate those up to a growing lim...
 * Range:     u8 n <= 26, u16 n <= 76, u32 n <= 76, u64 n <= 76, u128 n <= 76,
 *            big any n
 * Validated: full, pass, 76 terms through n = 76 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stddef.h>

static const uint64_t A291833_pr[15] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47};

static uint64_t *A291833_cand;
static size_t A291833_nc, A291833_cap;
static uint64_t A291833_L;
static uint64_t *A291833_rec;
static size_t A291833_nrec;

static void A291833_gen(size_t pi, uint64_t m, int maxe)
{
    if (A291833_nc == A291833_cap) {
        A291833_cap = A291833_cap ? A291833_cap * 2 : 1024;
        A291833_cand = (uint64_t *)realloc(A291833_cand, A291833_cap * sizeof(uint64_t));
    }
    A291833_cand[A291833_nc++] = m;
    if (pi >= 15) return;
    uint64_t p = A291833_pr[pi];
    uint64_t cur = m;
    for (int e = 1; e <= maxe; ++e) {
        if (cur > A291833_L / p) break;
        cur *= p;
        A291833_gen(pi + 1, cur, e);
    }
}

static int A291833_cmp(const void *x, const void *y)
{
    uint64_t a = *(const uint64_t *)x, b = *(const uint64_t *)y;
    return a < b ? -1 : (a > b ? 1 : 0);
}

static uint64_t A291833_count(const uint64_t *divs, size_t dv, size_t start, uint64_t m, int parts)
{
    if (parts == 1) return 1;
    uint64_t c = 0;
    for (size_t i = start; i < dv; ++i) {
        uint64_t d = divs[i];
        unsigned __int128 pw = 1;
        int j;
        for (j = 0; j < parts; ++j) {
            pw *= d;
            if (pw > m) break;
        }
        if (j < parts) break;
        if (m % d == 0) c += A291833_count(divs, dv, i, m / d, parts - 1);
    }
    return c;
}

static uint64_t A291833_f(uint64_t k)
{
    size_t cap = 1, dv = 1;
    uint64_t *divs = (uint64_t *)malloc(sizeof(uint64_t));
    divs[0] = 1;
    uint64_t m = k;
    for (int i = 0; i < 15 && m > 1; ++i) {
        uint64_t p = A291833_pr[i];
        int e = 0;
        while (m % p == 0) { m /= p; ++e; }
        if (!e) continue;
        size_t old = dv;
        size_t need = old * (size_t)(e + 1);
        if (need > cap) {
            cap = need;
            divs = (uint64_t *)realloc(divs, cap * sizeof(uint64_t));
        }
        uint64_t pw = 1;
        for (int t = 1; t <= e; ++t) {
            pw *= p;
            for (size_t j = 0; j < old; ++j) divs[dv++] = divs[j] * pw;
        }
    }
    qsort(divs, dv, sizeof(uint64_t), A291833_cmp);
    uint64_t r = A291833_count(divs, dv, 0, k, 5);
    free(divs);
    return r;
}

static void A291833_build(uint64_t L)
{
    A291833_L = L;
    A291833_nc = 0;
    A291833_gen(0, 1, 70);
    qsort(A291833_cand, A291833_nc, sizeof(uint64_t), A291833_cmp);
    free(A291833_rec);
    A291833_rec = (uint64_t *)malloc(A291833_nc * sizeof(uint64_t));
    A291833_nrec = 0;
    uint64_t best = 0;
    for (size_t i = 0; i < A291833_nc; ++i) {
        uint64_t v = A291833_f(A291833_cand[i]);
        if (v > best) {
            best = v;
            A291833_rec[A291833_nrec++] = v;
        }
    }
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    if (A291833_L == 0) A291833_build(1000000ULL);
    while (n > A291833_nrec && A291833_L < (UINT64_MAX / 16))
        A291833_build(A291833_L * 16);
    if (n > A291833_nrec) return 0;
    return (seq_t)A291833_rec[n - 1];
}
