/*
 * A373981  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => f(i) = f(j), where f(n) = [A107463(n), A181819(n), A373247(n)],
 *          for all i, j >= 1.
 * https://oeis.org/A373981
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of [A107463(n),
 *            A181819(n), A373247(n)]; computed by scanning 1..n and numbering
 *            distinct triples in order of first appearance
 * Range:     u8 n <= 364, u16 n <= 100000, u32 n <= 100000, u64 n <= 100000,
 *            u128 n <= 100000, big any n
 * Validated: full, pass, 100000 terms through n = 100000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>

typedef struct { uint64_t x, y, z; uint32_t rank; bool used; } A373981_ent;

static A373981_ent *A373981_tab = NULL;
static size_t A373981_cap = 0, A373981_cnt = 0;
static uint32_t *A373981_rk = NULL;
static uint64_t A373981_done = 0, A373981_rkcap = 0;

static uint64_t A373981_kth_prime(uint64_t k)
{
    uint64_t c = 1, cnt = 0;
    while (cnt < k) {
        c++;
        bool ok = true;
        for (uint64_t d = 2; d * d <= c; d++)
            if (c % d == 0) { ok = false; break; }
        if (ok) cnt++;
    }
    return c;
}

static uint64_t A373981_hash(uint64_t x, uint64_t y, uint64_t z)
{
    uint64_t h = x * 0x9E3779B97F4A7C15ULL;
    h ^= (h >> 29);
    h += y * 0xC2B2AE3D27D4EB4FULL;
    h ^= (h >> 31);
    h += z * 0x165667B19E3779F9ULL;
    h ^= (h >> 32);
    return h;
}

static void A373981_insert_raw(A373981_ent e)
{
    size_t i = (size_t)(A373981_hash(e.x, e.y, e.z) & (A373981_cap - 1));
    while (A373981_tab[i].used) i = (i + 1) & (A373981_cap - 1);
    A373981_tab[i] = e;
}

static void A373981_grow(void)
{
    size_t oldcap = A373981_cap;
    A373981_ent *old = A373981_tab;
    A373981_cap = oldcap ? oldcap * 2 : 1024;
    A373981_tab = (A373981_ent *)calloc(A373981_cap, sizeof(A373981_ent));
    if (!A373981_tab) abort();
    for (size_t i = 0; i < oldcap; i++)
        if (old[i].used) A373981_insert_raw(old[i]);
    free(old);
}

static uint32_t A373981_rank(uint64_t x, uint64_t y, uint64_t z)
{
    if ((A373981_cnt + 1) * 2 > A373981_cap) A373981_grow();
    size_t i = (size_t)(A373981_hash(x, y, z) & (A373981_cap - 1));
    while (A373981_tab[i].used) {
        if (A373981_tab[i].x == x && A373981_tab[i].y == y && A373981_tab[i].z == z)
            return A373981_tab[i].rank;
        i = (i + 1) & (A373981_cap - 1);
    }
    A373981_cnt++;
    A373981_tab[i].x = x; A373981_tab[i].y = y; A373981_tab[i].z = z;
    A373981_tab[i].rank = (uint32_t)A373981_cnt;
    A373981_tab[i].used = true;
    return (uint32_t)A373981_cnt;
}

static void A373981_triple(uint64_t m, uint64_t *x, uint64_t *y, uint64_t *z)
{
    uint64_t t = m, sum = 0, shadow = 1;
    int distinct = 0;
    uint64_t total_omega = 0;
    for (uint64_t p = 2; p <= t / p; p++) {
        if (t % p == 0) {
            uint64_t e = 0;
            while (t % p == 0) { t /= p; e++; sum += p; }
            total_omega += e;
            distinct++;
            shadow *= A373981_kth_prime(e);
        }
    }
    if (t > 1) {
        sum += t; total_omega++; distinct++;
        shadow *= A373981_kth_prime(1);
    }
    (void)distinct;
    if (m == 1 || total_omega == 1) sum = 1;
    *x = sum;
    *y = shadow;
    *z = m % shadow;
}

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    if (N > A373981_done) {
        if (N + 1 > A373981_rkcap) {
            uint64_t nc = A373981_rkcap ? A373981_rkcap : 1024;
            while (nc < N + 1) nc *= 2;
            A373981_rk = (uint32_t *)realloc(A373981_rk, nc * sizeof(uint32_t));
            if (!A373981_rk) abort();
            A373981_rkcap = nc;
        }
        for (uint64_t m = A373981_done + 1; m <= N; m++) {
            uint64_t x, y, z;
            A373981_triple(m, &x, &y, &z);
            A373981_rk[m] = A373981_rank(x, y, z);
        }
        A373981_done = N;
    }
    return (seq_t)A373981_rk[N];
}
