/*
 * A319186  Total number of three disjoint subsets of divisors of k, each of
 *          ones adding to sigma(k)/3, where k are the terms listed in
 *          A204830.
 * https://oeis.org/A319186
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   search. For each k with sigma(k) = 3*S and S >= k (in increasing
 *            order), count the subsets T of divisors containing k with sum(T)
 *            = S such that the other divisors can be split into two sets each
 *            summing to S. k is in A204830 iff that count is > 0, and a(n) is
 *            the count for the n-th such k
 * Range:     u8 n <= 11, u16 n <= 16, u32 n <= 16, u64 n <= 16, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

static unsigned long long *g_k = NULL;
static seq_t *g_v = NULL;
static size_t g_cnt = 0, g_cap = 0;
static unsigned long long g_next = 1;

/* DFS state */
static unsigned long long *s_small;   /* small divisors, descending */
static unsigned long long *s_suf;     /* suffix sums of small */
static int s_ns;
static unsigned char *s_chosen;
static uint64_t *s_base, *s_work;
static size_t s_W;
static unsigned long long s_S;
static unsigned long long s_count;

static void shift_or(uint64_t *b, size_t W, unsigned long long d) {
    size_t ws = (size_t)(d >> 6);
    unsigned bs = (unsigned)(d & 63);
    size_t j;
    if (ws >= W) return;
    for (j = W; j-- > ws;) {
        uint64_t v = b[j - ws] << bs;
        if (bs && j - ws >= 1) v |= b[j - ws - 1] >> (64 - bs);
        b[j] |= v;
    }
}

static void leaf(void) {
    int i;
    memcpy(s_work, s_base, s_W * sizeof(uint64_t));
    for (i = 0; i < s_ns; i++)
        if (!s_chosen[i]) shift_or(s_work, s_W, s_small[i]);
    if ((s_work[(size_t)(s_S >> 6)] >> (s_S & 63)) & 1ULL) s_count++;
}

static void dfs(int i, unsigned long long rem) {
    if (rem == 0) { leaf(); return; }
    if (i >= s_ns) return;
    if (s_suf[i] < rem) return;
    if (s_small[i] <= rem) {
        s_chosen[i] = 1;
        dfs(i + 1, rem - s_small[i]);
        s_chosen[i] = 0;
    }
    dfs(i + 1, rem);
}

static int cmp_desc(const void *x, const void *y) {
    unsigned long long p = *(const unsigned long long *)x, q = *(const unsigned long long *)y;
    return (p < q) ? 1 : (p > q ? -1 : 0);
}

static unsigned long long count_k(unsigned long long k) {
    unsigned long long sg = 0, d;
    size_t nd = 0, cap = 64;
    unsigned long long *divs;
    unsigned long long S, r;
    int i;
    /* quick sigma check */
    for (d = 1; d * d <= k; d++)
        if (k % d == 0) { sg += d; if (d * d != k) sg += k / d; }
    if (sg % 3 != 0 || sg < 3 * k) return 0;
    S = sg / 3;
    r = S - k;
    divs = (unsigned long long *)malloc(cap * sizeof(unsigned long long));
    for (d = 1; d * d <= k; d++) {
        if (k % d == 0) {
            if (nd + 2 > cap) { cap *= 2; divs = (unsigned long long *)realloc(divs, cap * sizeof(unsigned long long)); }
            divs[nd++] = d;
            if (d * d != k) divs[nd++] = k / d;
        }
    }
    qsort(divs, nd, sizeof(unsigned long long), cmp_desc);
    s_W = (size_t)(S >> 6) + 1;
    s_base = (uint64_t *)calloc(s_W, sizeof(uint64_t));
    s_work = (uint64_t *)malloc(s_W * sizeof(uint64_t));
    s_base[0] = 1;
    s_small = (unsigned long long *)malloc((nd + 1) * sizeof(unsigned long long));
    s_suf = (unsigned long long *)malloc((nd + 2) * sizeof(unsigned long long));
    s_chosen = (unsigned char *)calloc(nd + 1, 1);
    s_ns = 0;
    for (i = 0; i < (int)nd; i++) {
        if (divs[i] == k) continue;
        if (divs[i] > r) shift_or(s_base, s_W, divs[i]);
        else s_small[s_ns++] = divs[i];
    }
    s_suf[s_ns] = 0;
    for (i = s_ns - 1; i >= 0; i--) s_suf[i] = s_suf[i + 1] + s_small[i];
    s_S = S;
    s_count = 0;
    dfs(0, r);
    free(divs); free(s_base); free(s_work); free(s_small); free(s_suf); free(s_chosen);
    return s_count;
}

seq_t a(idx_t n) {
    while ((idx_t)g_cnt < n) {
        unsigned long long k = g_next++;
        unsigned long long c = count_k(k);
        if (c > 0) {
            if (g_cnt == g_cap) {
                size_t nc = g_cap ? g_cap * 2 : 64;
                g_k = (unsigned long long *)realloc(g_k, nc * sizeof(unsigned long long));
                g_v = mem_resize(seq_t, g_v, nc);
                g_cap = nc;
            }
            g_k[g_cnt] = k;
            g_v[g_cnt] = (seq_t)c;
            g_cnt++;
        }
    }
    return g_v[(size_t)(n - 1)];
}
