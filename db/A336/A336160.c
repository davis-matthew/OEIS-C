/*
 * A336160  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A335915(i) = A335915(j) and A336158(i) = A336158(j), for all i,
 *          j >= 1.
 * https://oeis.org/A336160
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of the pairs
 *            [A335915(n), A336158(n)]: a(n) = 1 + number of distinct pairs
 *            first occurring before the first occurrence of n's pair
 *            (computed incrementally, with hashing)
 * Range:     u8 n <= 106, u16 n <= 5170, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

#define A336160_HS (1u << 18)

static idx_t A336160_odd(idx_t x)
{
    if (x == 0) return 0;
    while ((x & 1) == 0) x >>= 1;
    return x;
}

static seq_t A336160_fp(idx_t p)
{
    if (p == 2) return (seq_t)1;
    return (seq_t)A336160_odd(p - 1) * (seq_t)A336160_odd(p + 1);
}

static void A336160_pair(idx_t n, seq_t *px, seq_t *py)
{
    static const unsigned pr[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};
    unsigned ex[24];
    int cnt = 0;
    seq_t x = (seq_t)1;
    idx_t m = n;
    for (idx_t p = 2; p <= m / p; ++p) {
        if (m % p == 0) {
            seq_t f = A336160_fp(p);
            unsigned e = 0;
            while (m % p == 0) {
                m /= p;
                x *= f;
                ++e;
            }
            if (p != 2) ex[cnt++] = e;
        }
    }
    if (m > 1) {
        x *= A336160_fp(m);
        if (m != 2) ex[cnt++] = 1;
    }
    for (int i = 1; i < cnt; ++i) {
        unsigned v = ex[i];
        int j = i - 1;
        while (j >= 0 && ex[j] < v) {
            ex[j + 1] = ex[j];
            --j;
        }
        ex[j + 1] = v;
    }
    seq_t y = (seq_t)1;
    for (int i = 0; i < cnt; ++i)
        for (unsigned k = 0; k < ex[i]; ++k)
            y *= (seq_t)pr[i];
    *px = x;
    *py = y;
}

static unsigned long long *A336160_memo = NULL;
static size_t A336160_memo_cnt = 0, A336160_memo_cap = 0;
static seq_t *A336160_kx = NULL, *A336160_ky = NULL;
static size_t *A336160_nxt = NULL;
static size_t A336160_reps = 0, A336160_rcap = 0;
static size_t A336160_head[A336160_HS];

static void A336160_grow_reps(void)
{
    size_t nc = A336160_rcap ? A336160_rcap * 2 : 1024;
    seq_t *nx = mem_new(seq_t, nc);
    seq_t *ny = mem_new(seq_t, nc);
    size_t *nn = (size_t *)malloc(nc * sizeof(size_t));
    for (size_t i = 0; i < A336160_reps; ++i) {
        nx[i] = A336160_kx[i];
        ny[i] = A336160_ky[i];
        nn[i] = A336160_nxt[i];
    }
    if (A336160_kx) mem_free(A336160_kx);
    if (A336160_ky) mem_free(A336160_ky);
    free(A336160_nxt);
    A336160_kx = nx; A336160_ky = ny; A336160_nxt = nn;
    A336160_rcap = nc;
}

seq_t a(idx_t n)
{
    while (A336160_memo_cnt < (size_t)n) {
        if (A336160_memo_cnt == A336160_memo_cap) {
            size_t nc = A336160_memo_cap ? A336160_memo_cap * 2 : 1024;
            unsigned long long *nm = (unsigned long long *)malloc(nc * sizeof(unsigned long long));
            for (size_t i = 0; i < A336160_memo_cnt; ++i) nm[i] = A336160_memo[i];
            free(A336160_memo);
            A336160_memo = nm;
            A336160_memo_cap = nc;
        }
        idx_t k = (idx_t)A336160_memo_cnt + 1;
        seq_t x, y;
        A336160_pair(k, &x, &y);
        unsigned long long h = (unsigned long long)(x % (seq_t)1000003) * 1000033ULL
                             + (unsigned long long)(y % (seq_t)999983);
        h = (h ^ (h >> 17)) & (A336160_HS - 1);
        size_t id = 0;
        size_t cur = A336160_head[h];
        while (cur) {
            size_t r = cur - 1;
            if (A336160_kx[r] == x && A336160_ky[r] == y) { id = r + 1; break; }
            cur = A336160_nxt[r];
        }
        if (!id) {
            if (A336160_reps == A336160_rcap) A336160_grow_reps();
            size_t r = A336160_reps++;
            A336160_kx[r] = x;
            A336160_ky[r] = y;
            A336160_nxt[r] = A336160_head[h];
            A336160_head[h] = r + 1;
            id = r + 1;
        }
        A336160_memo[A336160_memo_cnt++] = (unsigned long long)id;
    }
    return (seq_t)A336160_memo[(size_t)n - 1];
}
