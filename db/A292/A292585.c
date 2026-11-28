/*
 * A292585  Restricted growth sequence transform of A278222(A292385(n)).
 * https://oeis.org/A292585
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of
 *            A278222(A292385(n)). Computed by sieve: walk n -> A252463(n) to
 *            the root 1. The 4k+1 nodes on the path, including the root, form
 *            runs; the sorted multiset of run lengths gives the class. n = 1
 *            is special (A292385(1) = 0) and gets the empty multiset....
 * Range:     u8 n <= 2320, u16 n <= 16384, u32 n <= 16384, u64 n <= 16384,
 *            u128 n <= 16384, big any n
 * Validated: full, pass, 16384 terms through n = 16384 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

static uint32_t *A292585_spf = NULL, *A292585_par = NULL, *A292585_prevp = NULL;
static uint32_t *A292585_cls = NULL, *A292585_buf = NULL;
static size_t A292585_lim = 0, A292585_done = 0;

static uint32_t *A292585_pool = NULL;
static size_t A292585_poolsz = 0, A292585_poolcap = 0;
static size_t *A292585_off = NULL, *A292585_len = NULL;
static uint64_t *A292585_hash = NULL;
static size_t A292585_ncls = 0, A292585_ccap = 0;

static int A292585_cmp(const void *x, const void *y)
{
    uint32_t u = *(const uint32_t *)x, v = *(const uint32_t *)y;
    return (u > v) - (u < v);
}

static void A292585_build(size_t L)
{
    size_t i, j;
    uint32_t last;
    free(A292585_spf); free(A292585_par); free(A292585_prevp); free(A292585_buf);
    A292585_spf = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    A292585_par = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    A292585_prevp = (uint32_t *)calloc(L + 1, sizeof(uint32_t));
    A292585_buf = (uint32_t *)calloc(L + 2, sizeof(uint32_t));
    A292585_cls = (uint32_t *)realloc(A292585_cls, (L + 1) * sizeof(uint32_t));
    for (i = 2; i <= L; i++) {
        if (A292585_spf[i] == 0) {
            A292585_spf[i] = (uint32_t)i;
            for (j = i * i; j <= L; j += i)
                if (A292585_spf[j] == 0) A292585_spf[j] = (uint32_t)i;
        }
    }
    last = 1;
    for (i = 2; i <= L; i++) {
        A292585_prevp[i] = last;
        if (A292585_spf[i] == i) last = (uint32_t)i;
    }
    A292585_par[1] = 1;
    for (i = 2; i <= L; i++) {
        if ((i & 1) == 0) A292585_par[i] = (uint32_t)(i / 2);
        else {
            uint32_t p = A292585_spf[i];
            size_t q = i / p;
            uint32_t gq = (q == 1) ? 1u : A292585_par[q];
            A292585_par[i] = A292585_prevp[p] * gq;
        }
    }
    A292585_lim = L;
}

static size_t A292585_classify(uint32_t m)
{
    size_t cnt = 0, k, i;
    uint32_t cur = 0, v = m;
    uint64_t h;
    if (m != 1) {
        for (;;) {
            if (v % 4 == 1) cur++;
            else if (cur) { A292585_buf[cnt++] = cur; cur = 0; }
            if (v == 1) break;
            v = A292585_par[v];
        }
        if (cur) A292585_buf[cnt++] = cur;
        if (cnt > 1) qsort(A292585_buf, cnt, sizeof(uint32_t), A292585_cmp);
    }
    h = 1469598103934665603ULL ^ (uint64_t)cnt;
    h *= 1099511628211ULL;
    for (i = 0; i < cnt; i++) {
        h ^= (uint64_t)A292585_buf[i];
        h *= 1099511628211ULL;
    }
    for (k = 0; k < A292585_ncls; k++) {
        if (A292585_hash[k] == h && A292585_len[k] == cnt &&
            (cnt == 0 || memcmp(A292585_pool + A292585_off[k], A292585_buf,
                                cnt * sizeof(uint32_t)) == 0))
            return k + 1;
    }
    if (A292585_ncls >= A292585_ccap) {
        A292585_ccap = A292585_ccap ? A292585_ccap * 2 : 256;
        A292585_off = (size_t *)realloc(A292585_off, A292585_ccap * sizeof(size_t));
        A292585_len = (size_t *)realloc(A292585_len, A292585_ccap * sizeof(size_t));
        A292585_hash = (uint64_t *)realloc(A292585_hash, A292585_ccap * sizeof(uint64_t));
    }
    if (A292585_poolsz + cnt > A292585_poolcap) {
        size_t nc = A292585_poolcap ? A292585_poolcap : 4096;
        while (nc < A292585_poolsz + cnt) nc *= 2;
        A292585_pool = (uint32_t *)realloc(A292585_pool, nc * sizeof(uint32_t));
        A292585_poolcap = nc;
    }
    if (cnt) memcpy(A292585_pool + A292585_poolsz, A292585_buf, cnt * sizeof(uint32_t));
    A292585_off[A292585_ncls] = A292585_poolsz;
    A292585_len[A292585_ncls] = cnt;
    A292585_hash[A292585_ncls] = h;
    A292585_poolsz += cnt;
    A292585_ncls++;
    return A292585_ncls;
}

seq_t a(idx_t n)
{
    size_t target = (size_t)n, m;
    if (target > A292585_lim) {
        size_t L = A292585_lim ? A292585_lim * 2 : 1024;
        while (L < target) L *= 2;
        A292585_build(L);
    }
    for (m = A292585_done + 1; m <= target; m++) {
        A292585_cls[m] = (uint32_t)A292585_classify((uint32_t)m);
        A292585_done = m;
    }
    return (seq_t)A292585_cls[target];
}
