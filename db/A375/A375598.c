/*
 * A375598  Records of A294336 and A294337.
 * https://oeis.org/A375598
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th record value of A294337(m) = Sum_{d|m} A294336(d).
 *            For m = Prod p_i^e_i: A294337(m) = 1 + Sum_{h>=1}
 *            A294336(h)*(Prod_i (floor(e_i/h)+1) - 1). Since this depends
 *            only on the exponent multiset, record indices are products of
 *            primorials (A025487); found by enumerating those up to a boun...
 * Range:     u8 n <= 53, u16 n <= 60, u32 n <= 60, u64 n <= 60, u128 n <= 60,
 *            big any n
 * Validated: partial, pass, 60 terms through n = 60 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

typedef unsigned __int128 A375598_u128;

typedef struct { A375598_u128 m; uint64_t f; } A375598_item;

static uint64_t A375598_B[130];
static bool A375598_B_ready = false;
static uint64_t A375598_primes[40];
static int A375598_np = 0;

static A375598_item *A375598_items = NULL;
static size_t A375598_icnt = 0, A375598_icap = 0;

static uint64_t *A375598_recs = NULL;
static idx_t A375598_rcnt = 0;
static int A375598_kbits = 0;

static uint64_t A375598_gcd(uint64_t x, uint64_t y) {
    while (y) { uint64_t t = x % y; x = y; y = t; }
    return x;
}

static void A375598_init(void) {
    /* A294336(h) for h <= 129 */
    A375598_B[0] = 0;
    A375598_B[1] = 1;
    for (uint64_t h = 2; h < 130; ++h) {
        uint64_t t = h, g = 0;
        for (uint64_t p = 2; p * p <= t; ++p) {
            if (t % p == 0) {
                uint64_t e = 0;
                while (t % p == 0) { t /= p; ++e; }
                g = g ? A375598_gcd(g, e) : e;
            }
        }
        if (t > 1) g = g ? A375598_gcd(g, 1) : 1;
        uint64_t s = 0;
        for (uint64_t d = 1; d <= g; ++d)
            if (g % d == 0) s += A375598_B[d];
        A375598_B[h] = s;
    }
    /* first 40 primes */
    A375598_np = 0;
    for (uint64_t c = 2; A375598_np < 40; ++c) {
        bool pr = true;
        for (uint64_t d = 2; d * d <= c; ++d)
            if (c % d == 0) { pr = false; break; }
        if (pr) A375598_primes[A375598_np++] = c;
    }
    A375598_B_ready = true;
}

static uint64_t A375598_f(const int *e, int k) {
    if (k == 0) return 1;
    uint64_t f = 1;
    int E = e[0];
    for (int h = 1; h <= E; ++h) {
        uint64_t prod = 1;
        for (int i = 0; i < k; ++i) {
            if (e[i] < h) break;
            prod *= (uint64_t)(e[i] / h + 1);
        }
        f += A375598_B[h] * (prod - 1);
    }
    return f;
}

static void A375598_push(A375598_u128 m, uint64_t f) {
    if (A375598_icnt == A375598_icap) {
        size_t nc = A375598_icap ? A375598_icap * 2 : 4096;
        A375598_item *p = (A375598_item *)realloc(A375598_items, nc * sizeof(A375598_item));
        if (!p) return;
        A375598_items = p;
        A375598_icap = nc;
    }
    A375598_items[A375598_icnt].m = m;
    A375598_items[A375598_icnt].f = f;
    ++A375598_icnt;
}

static void A375598_dfs(int idx, int maxe, A375598_u128 m, A375598_u128 X, int *e) {
    if (idx >= A375598_np) return;
    A375598_u128 p = (A375598_u128)A375598_primes[idx];
    A375598_u128 cur = m;
    for (int x = 1; x <= maxe; ++x) {
        if (cur > X / p) break;
        cur *= p;
        e[idx] = x;
        A375598_push(cur, A375598_f(e, idx + 1));
        A375598_dfs(idx + 1, x, cur, X, e);
    }
    e[idx] = 0;
}

static int A375598_cmp(const void *a, const void *b) {
    const A375598_item *x = (const A375598_item *)a;
    const A375598_item *y = (const A375598_item *)b;
    return (x->m > y->m) - (x->m < y->m);
}

static void A375598_build(int kbits) {
    A375598_u128 X = ((A375598_u128)1) << kbits;
    int e[40];
    for (int i = 0; i < 40; ++i) e[i] = 0;
    A375598_icnt = 0;
    A375598_push((A375598_u128)1, 1);
    A375598_dfs(0, kbits, (A375598_u128)1, X, e);
    qsort(A375598_items, A375598_icnt, sizeof(A375598_item), A375598_cmp);

    if (A375598_recs) free(A375598_recs);
    A375598_recs = (uint64_t *)malloc((A375598_icnt + 1) * sizeof(uint64_t));
    A375598_rcnt = 0;
    uint64_t best = 0;
    for (size_t i = 0; i < A375598_icnt; ++i) {
        if (A375598_items[i].f > best) {
            best = A375598_items[i].f;
            A375598_recs[A375598_rcnt++] = best;
        }
    }
    A375598_kbits = kbits;
}

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    if (!A375598_B_ready) A375598_init();
    if (A375598_kbits == 0) A375598_build(24);
    while (A375598_rcnt < n) {
        if (A375598_kbits >= 124) return (seq_t)0;
        int nk = A375598_kbits + 4;
        if (nk > 124) nk = 124;
        A375598_build(nk);
    }
    return (seq_t)A375598_recs[n - 1];
}
