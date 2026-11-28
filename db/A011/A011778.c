/*
 * A011778  Numbers k where A011776(k) grows.
 * https://oeis.org/A011778
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, nice, easy
 * Formula:   a(1) = 2; a(n) = records of A011776 (equivalently the distinct
 *            values of A092427). Search: g(k) = max m with k^m | (k-1)!, so
 *            A011776(k) = g(k)+1. If p^e || k, then g(k) < k/((p-1)e). Any k
 *            with some (p-1)e >= C therefore has g(k) < k/C. The code lists
 *            every k whose prime powers all have (p-1)e <...
 * Range:     u8 n <= 16, u16 n <= 57, u32 n <= 544, u64 n <= 697,
 *            u128 n <= 697, big any n
 * Validated: full, pass, 697 terms through n = 697 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct { uint64_t k; uint64_t g; } A011778_cand;

static const unsigned A011778_pr[] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53,59,61};
#define A011778_NP 18
#define A011778_LIM (1ULL << 63)

static unsigned A011778_C;
static int A011778_ex[A011778_NP];
static A011778_cand *A011778_buf = NULL;
static size_t A011778_cnt = 0, A011778_cap = 0;

static uint64_t A011778_leg(uint64_t x, uint64_t p)
{
    uint64_t v = 0;
    while (x) { x /= p; v += x; }
    return v;
}

static void A011778_add(uint64_t k)
{
    uint64_t g = UINT64_MAX;
    for (int j = 0; j < A011778_NP; ++j) {
        if (A011778_ex[j]) {
            uint64_t q = A011778_leg(k - 1, A011778_pr[j]) / (uint64_t)A011778_ex[j];
            if (q < g) g = q;
        }
    }
    if (g == UINT64_MAX) g = 0;
    if (A011778_cnt == A011778_cap) {
        A011778_cap = A011778_cap ? A011778_cap * 2 : 4096;
        A011778_buf = (A011778_cand *)realloc(A011778_buf, A011778_cap * sizeof(A011778_cand));
    }
    A011778_buf[A011778_cnt].k = k;
    A011778_buf[A011778_cnt].g = g;
    ++A011778_cnt;
}

static void A011778_dfs(int start, uint64_t cur)
{
    for (int j = start; j < A011778_NP; ++j) {
        uint64_t p = A011778_pr[j];
        if (p - 1 >= A011778_C) break;
        uint64_t c = cur;
        int e = 0;
        while ((uint64_t)(e + 1) * (p - 1) < A011778_C && c <= (A011778_LIM - 1) / p) {
            c *= p;
            ++e;
            A011778_ex[j] = e;
            A011778_add(c);
            A011778_dfs(j + 1, c);
        }
        A011778_ex[j] = 0;
    }
}

static int A011778_cmp(const void *a, const void *b)
{
    uint64_t x = ((const A011778_cand *)a)->k;
    uint64_t y = ((const A011778_cand *)b)->k;
    return x < y ? -1 : (x > y ? 1 : 0);
}

static uint64_t *A011778_rec = NULL;
static size_t A011778_nrec = 0;
static unsigned A011778_curC = 0;

static void A011778_build(unsigned C)
{
    A011778_C = C;
    A011778_cnt = 0;
    for (int j = 0; j < A011778_NP; ++j) A011778_ex[j] = 0;
    A011778_dfs(0, 1ULL);
    qsort(A011778_buf, A011778_cnt, sizeof(A011778_cand), A011778_cmp);
    free(A011778_rec);
    A011778_rec = (uint64_t *)malloc((A011778_cnt + 2) * sizeof(uint64_t));
    size_t r = 0;
    A011778_rec[r++] = 2ULL;
    uint64_t best = 0;
    uint64_t prevg = 0;
    bool first = true;
    for (size_t i = 0; i < A011778_cnt; ++i) {
        if (A011778_buf[i].g > best) {
            uint64_t k = A011778_buf[i].k;
            if (!first) {
                unsigned __int128 bound = (unsigned __int128)C * prevg;
                if ((unsigned __int128)k > bound) break;
            }
            first = false;
            best = A011778_buf[i].g;
            prevg = best;
            A011778_rec[r++] = k;
        }
    }
    A011778_nrec = r;
    A011778_curC = C;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    if (A011778_curC == 0) A011778_build(4);
    while ((uint64_t)n > A011778_nrec && A011778_curC < 64)
        A011778_build(A011778_curC + 1);
    if ((uint64_t)n > A011778_nrec) return (seq_t)0;
    return (seq_t)A011778_rec[(size_t)(n - 1)];
}
