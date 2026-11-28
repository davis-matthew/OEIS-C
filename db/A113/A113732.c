/*
 * A113732  Records in A111273.
 * https://oeis.org/A113732
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record (new maximum) of A111273, where A111273(m) is
 *            the smallest divisor of m(m+1)/2 not already in that sequence;
 *            computed by direct simulation
 * Range:     u8 n <= 7, u16 n <= 14, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 35 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

static uint64_t *A113732_tab = NULL;
static size_t A113732_cap = 0;
static size_t A113732_cnt = 0;
static uint64_t A113732_mask = 0;
static uint64_t *A113732_recs = NULL;
static size_t A113732_nrec = 0;
static size_t A113732_reccap = 0;
static uint64_t A113732_next = 1;
static uint64_t A113732_max = 0;
static uint64_t A113732_divs[200000];

static uint64_t A113732_hash(uint64_t x)
{
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

static bool A113732_has(uint64_t v)
{
    if (!A113732_cap) return false;
    uint64_t i = A113732_hash(v) & A113732_mask;
    while (A113732_tab[i]) {
        if (A113732_tab[i] == v) return true;
        i = (i + 1) & A113732_mask;
    }
    return false;
}

static void A113732_raw_insert(uint64_t v)
{
    uint64_t i = A113732_hash(v) & A113732_mask;
    while (A113732_tab[i]) i = (i + 1) & A113732_mask;
    A113732_tab[i] = v;
}

static void A113732_insert(uint64_t v)
{
    if ((A113732_cnt + 1) * 2 > A113732_cap) {
        size_t nc = A113732_cap ? A113732_cap * 2 : 1024;
        uint64_t *old = A113732_tab;
        size_t oc = A113732_cap;
        A113732_tab = (uint64_t *)calloc(nc, sizeof(uint64_t));
        A113732_cap = nc;
        A113732_mask = nc - 1;
        for (size_t i = 0; i < oc; i++)
            if (old[i]) A113732_raw_insert(old[i]);
        free(old);
    }
    A113732_raw_insert(v);
    A113732_cnt++;
}

static int A113732_cmp(const void *a, const void *b)
{
    uint64_t x = *(const uint64_t *)a, y = *(const uint64_t *)b;
    if (x < y) return -1;
    return x > y;
}

static void A113732_factor(uint64_t m, uint64_t *p, int *e, int *k)
{
    for (uint64_t d = 2; d * d <= m; d++) {
        if (m % d == 0) {
            int c = 0;
            while (m % d == 0) { m /= d; c++; }
            int found = 0;
            for (int j = 0; j < *k; j++)
                if (p[j] == d) { e[j] += c; found = 1; break; }
            if (!found) { p[*k] = d; e[*k] = c; (*k)++; }
        }
    }
    if (m > 1) {
        int found = 0;
        for (int j = 0; j < *k; j++)
            if (p[j] == m) { e[j] += 1; found = 1; break; }
        if (!found) { p[*k] = m; e[*k] = 1; (*k)++; }
    }
}

static uint64_t A113732_step(uint64_t n)
{
    uint64_t p[64];
    int e[64];
    int k = 0;
    A113732_factor(n, p, e, &k);
    A113732_factor(n + 1, p, e, &k);
    for (int j = 0; j < k; j++)
        if (p[j] == 2) e[j] -= 1;
    size_t len = 1;
    A113732_divs[0] = 1;
    for (int j = 0; j < k; j++) {
        size_t base = len;
        uint64_t pw = 1;
        for (int t = 1; t <= e[j]; t++) {
            pw *= p[j];
            for (size_t i = 0; i < base; i++)
                A113732_divs[len++] = A113732_divs[i] * pw;
        }
    }
    qsort(A113732_divs, len, sizeof(uint64_t), A113732_cmp);
    uint64_t ans = 0;
    for (size_t i = 0; i < len; i++) {
        if (!A113732_has(A113732_divs[i])) { ans = A113732_divs[i]; break; }
    }
    A113732_insert(ans);
    return ans;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    while (A113732_nrec < (size_t)n && A113732_next < 3000000ULL) {
        uint64_t v = A113732_step(A113732_next++);
        if (v > A113732_max) {
            A113732_max = v;
            if (A113732_nrec == A113732_reccap) {
                A113732_reccap = A113732_reccap ? A113732_reccap * 2 : 64;
                A113732_recs = (uint64_t *)realloc(A113732_recs, A113732_reccap * sizeof(uint64_t));
            }
            A113732_recs[A113732_nrec++] = v;
        }
    }
    if ((size_t)n > A113732_nrec) return 0;
    return (seq_t)A113732_recs[(size_t)n - 1];
}
