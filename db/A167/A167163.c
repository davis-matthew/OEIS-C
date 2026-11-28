/*
 * A167163  Number of times n is "catapulted" in generation of the Catapult
 *          Sequence (A167161).
 * https://oeis.org/A167163
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   no closed form; simulate the catapult process of A167161 (at
 *            step s, the element at position s+1 is moved forward by
 *            A167161(s) positions) using an implicit treap, and count how
 *            many times n is moved until n itself reaches position s and
 *            becomes the catapulting element
 * Range:     u8 n <= 2000, u16 n <= 2000, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2001 terms through n = 2000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* Implicit treap: node id k (k >= 1) holds the value k-1. Id 0 is null. */
static uint32_t *A167163_L = NULL, *A167163_R = NULL, *A167163_SZ = NULL, *A167163_PRI = NULL;
static uint32_t *A167163_CNT = NULL;
static unsigned char *A167163_FIN = NULL;
static size_t A167163_cap = 0;      /* allocated node slots */
static size_t A167163_len = 0;      /* number of nodes in treap */
static uint32_t A167163_root = 0;
static size_t A167163_step = 0;     /* next step to perform */
static uint32_t A167163_rng = 2463534242u;

static uint32_t A167163_rand(void)
{
    uint32_t x = A167163_rng;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    A167163_rng = x;
    return x;
}

static void A167163_grow(size_t need)
{
    if (need <= A167163_cap) return;
    size_t nc = A167163_cap ? A167163_cap : 1024;
    while (nc < need) nc *= 2;
    A167163_L   = (uint32_t *)realloc(A167163_L,   nc * sizeof(uint32_t));
    A167163_R   = (uint32_t *)realloc(A167163_R,   nc * sizeof(uint32_t));
    A167163_SZ  = (uint32_t *)realloc(A167163_SZ,  nc * sizeof(uint32_t));
    A167163_PRI = (uint32_t *)realloc(A167163_PRI, nc * sizeof(uint32_t));
    A167163_CNT = (uint32_t *)realloc(A167163_CNT, nc * sizeof(uint32_t));
    A167163_FIN = (unsigned char *)realloc(A167163_FIN, nc);
    memset(A167163_L   + A167163_cap, 0, (nc - A167163_cap) * sizeof(uint32_t));
    memset(A167163_R   + A167163_cap, 0, (nc - A167163_cap) * sizeof(uint32_t));
    memset(A167163_SZ  + A167163_cap, 0, (nc - A167163_cap) * sizeof(uint32_t));
    memset(A167163_PRI + A167163_cap, 0, (nc - A167163_cap) * sizeof(uint32_t));
    memset(A167163_CNT + A167163_cap, 0, (nc - A167163_cap) * sizeof(uint32_t));
    memset(A167163_FIN + A167163_cap, 0, nc - A167163_cap);
    A167163_cap = nc;
}

static void A167163_upd(uint32_t t)
{
    A167163_SZ[t] = 1 + A167163_SZ[A167163_L[t]] + A167163_SZ[A167163_R[t]];
}

/* first k elements of t go to *a, rest to *b */
static void A167163_split(uint32_t t, uint32_t k, uint32_t *a, uint32_t *b)
{
    if (!t) { *a = 0; *b = 0; return; }
    uint32_t ls = A167163_SZ[A167163_L[t]];
    if (ls >= k) {
        uint32_t x, y;
        A167163_split(A167163_L[t], k, &x, &y);
        A167163_L[t] = y;
        A167163_upd(t);
        *a = x; *b = t;
    } else {
        uint32_t x, y;
        A167163_split(A167163_R[t], k - ls - 1, &x, &y);
        A167163_R[t] = x;
        A167163_upd(t);
        *a = t; *b = y;
    }
}

static uint32_t A167163_merge(uint32_t a, uint32_t b)
{
    if (!a) return b;
    if (!b) return a;
    if (A167163_PRI[a] > A167163_PRI[b]) {
        A167163_R[a] = A167163_merge(A167163_R[a], b);
        A167163_upd(a);
        return a;
    } else {
        A167163_L[b] = A167163_merge(a, A167163_L[b]);
        A167163_upd(b);
        return b;
    }
}

static uint32_t A167163_kth(size_t k)
{
    uint32_t t = A167163_root;
    for (;;) {
        size_t ls = A167163_SZ[A167163_L[t]];
        if (k < ls) t = A167163_L[t];
        else if (k == ls) return t;
        else { k -= ls + 1; t = A167163_R[t]; }
    }
}

static void A167163_ensure_len(size_t L)
{
    if (L <= A167163_len) return;
    A167163_grow(L + 1);
    while (A167163_len < L) {
        uint32_t id = (uint32_t)(++A167163_len);
        A167163_L[id] = 0; A167163_R[id] = 0; A167163_SZ[id] = 1;
        A167163_PRI[id] = A167163_rand();
        A167163_root = A167163_merge(A167163_root, id);
    }
}

static void A167163_do_step(void)
{
    size_t s = A167163_step;
    A167163_ensure_len(s + 2);
    uint32_t t = A167163_kth(s);
    A167163_FIN[t] = 1;                       /* value t-1 is now fixed */
    size_t v = (size_t)(t - 1);
    size_t ni = s + 1 + v;
    A167163_ensure_len(ni + 2);

    uint32_t A, B, X, C, D, E;
    A167163_split(A167163_root, (uint32_t)(s + 1), &A, &B);
    A167163_split(B, 1, &X, &C);
    A167163_root = A167163_merge(A, C);
    A167163_split(A167163_root, (uint32_t)ni, &D, &E);
    A167163_root = A167163_merge(A167163_merge(D, X), E);

    A167163_CNT[X] += 1;
    A167163_step = s + 1;
}

seq_t a(idx_t n)
{
    size_t id = (size_t)n + 1;
    A167163_ensure_len(id + 1);
    while (!A167163_FIN[id]) A167163_do_step();
    return (seq_t)A167163_CNT[id];
}
