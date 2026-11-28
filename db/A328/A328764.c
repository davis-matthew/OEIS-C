/*
 * A328764  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A328763(i) = A328763(j) for all i, j.
 * https://oeis.org/A328764
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of A328763, where
 *            A328763(n) = A328613(A276086(n)). Computed by scanning n = 0, 1,
 *            2, ... and numbering distinct A328763 values in order of first
 *            appearance. A328763(n) is identified exactly by its exponent
 *            signature: A276086(n) is held as a multiprecis...
 * Range:     u8 n <= 550, u16 n <= 32768, u32 n <= 32768, u64 n <= 32768,
 *            u128 n <= 32768, big any n
 * Validated: full, pass, 32769 terms through n = 32768 (2026-11-26)
 * Helpers:   next_prime
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/next_prime.h"

#define A328764_LIMBS 96
#define A328764_KEYMAX 2048

static void A328764_mul(uint32_t *x, int *xl, uint32_t m)
{
    uint64_t c = 0;
    for (int i = 0; i < *xl; ++i) {
        uint64_t t = (uint64_t)x[i] * m + c;
        x[i] = (uint32_t)t;
        c = t >> 32;
    }
    if (c && *xl < A328764_LIMBS) x[(*xl)++] = (uint32_t)c;
}

static uint32_t A328764_div(uint32_t *x, int *xl, uint32_t d)
{
    uint64_t r = 0;
    for (int i = *xl - 1; i >= 0; --i) {
        uint64_t cur = (r << 32) | x[i];
        x[i] = (uint32_t)(cur / d);
        r = cur % d;
    }
    while (*xl > 1 && x[*xl - 1] == 0) (*xl)--;
    return (uint32_t)r;
}

static uint32_t A328764_mod(const uint32_t *x, int xl, uint32_t d)
{
    uint64_t r = 0;
    for (int i = xl - 1; i >= 0; --i) {
        uint64_t cur = (r << 32) | x[i];
        r = cur % d;
    }
    return (uint32_t)r;
}

static uint32_t A328764_key(idx_t n, uint16_t *key)
{
    uint32_t x[A328764_LIMBS];
    int xl = 1;
    x[0] = 1;
    idx_t r = n;
    uint64_t q = 2;
    while (r > 0) {
        idx_t d = r % q;
        r /= q;
        for (idx_t i = 0; i < d; ++i) A328764_mul(x, &xl, (uint32_t)q);
        q = next_prime(q);
    }
    uint32_t L = 0;
    uint64_t p = 2;
    uint32_t t[A328764_LIMBS];
    while (!(xl == 1 && x[0] == 0) && L < A328764_KEYMAX) {
        int tl = xl;
        memcpy(t, x, sizeof(uint32_t) * (size_t)xl);
        uint32_t e = 0;
        while (A328764_mod(t, tl, (uint32_t)p) == 0) {
            A328764_div(t, &tl, (uint32_t)p);
            e++;
        }
        key[L++] = (uint16_t)e;
        A328764_div(x, &xl, (uint32_t)p);
        p = next_prime(p);
    }
    return L;
}

static uint64_t A328764_hash(const uint16_t *k, uint32_t L)
{
    uint64_t h = 1469598103934665603ULL ^ L;
    h *= 1099511628211ULL;
    for (uint32_t i = 0; i < L; ++i) {
        h ^= (uint64_t)k[i] + 0x9e37u;
        h *= 1099511628211ULL;
    }
    return h;
}

static uint16_t *A328764_pool = 0;
static size_t A328764_plen = 0, A328764_pcap = 0;
static size_t *A328764_koff = 0;
static uint32_t *A328764_klen = 0;
static uint64_t *A328764_khash = 0;
static size_t A328764_nk = 0, A328764_kcap = 0;
static uint32_t *A328764_ht = 0;
static size_t A328764_hcap = 0;
static uint32_t *A328764_rgs = 0;
static size_t A328764_done = 0, A328764_rcap = 0;

static void A328764_rehash(size_t nc)
{
    uint32_t *nt = (uint32_t *)calloc(nc, sizeof(uint32_t));
    for (size_t i = 0; i < A328764_nk; ++i) {
        size_t s = (size_t)(A328764_khash[i] & (nc - 1));
        while (nt[s]) s = (s + 1) & (nc - 1);
        nt[s] = (uint32_t)(i + 1);
    }
    free(A328764_ht);
    A328764_ht = nt;
    A328764_hcap = nc;
}

static uint32_t A328764_lookup(const uint16_t *k, uint32_t L)
{
    if (A328764_hcap == 0) A328764_rehash(1024);
    uint64_t h = A328764_hash(k, L);
    size_t s = (size_t)(h & (A328764_hcap - 1));
    while (A328764_ht[s]) {
        size_t id = A328764_ht[s] - 1;
        if (A328764_khash[id] == h && A328764_klen[id] == L &&
            memcmp(A328764_pool + A328764_koff[id], k, sizeof(uint16_t) * L) == 0)
            return (uint32_t)(id + 1);
        s = (s + 1) & (A328764_hcap - 1);
    }
    /* insert new key */
    if (A328764_nk == A328764_kcap) {
        size_t nc = A328764_kcap ? A328764_kcap * 2 : 1024;
        A328764_koff = (size_t *)realloc(A328764_koff, nc * sizeof(size_t));
        A328764_klen = (uint32_t *)realloc(A328764_klen, nc * sizeof(uint32_t));
        A328764_khash = (uint64_t *)realloc(A328764_khash, nc * sizeof(uint64_t));
        A328764_kcap = nc;
    }
    while (A328764_plen + L > A328764_pcap) {
        size_t nc = A328764_pcap ? A328764_pcap * 2 : 65536;
        A328764_pool = (uint16_t *)realloc(A328764_pool, nc * sizeof(uint16_t));
        A328764_pcap = nc;
    }
    if (L) memcpy(A328764_pool + A328764_plen, k, sizeof(uint16_t) * L);
    size_t id = A328764_nk++;
    A328764_koff[id] = A328764_plen;
    A328764_klen[id] = L;
    A328764_khash[id] = h;
    A328764_plen += L;
    A328764_ht[s] = (uint32_t)(id + 1);
    if (A328764_nk * 2 > A328764_hcap) A328764_rehash(A328764_hcap * 2);
    return (uint32_t)(id + 1);
}

seq_t a(idx_t n)
{
    static uint16_t key[A328764_KEYMAX];
    while (A328764_done <= (size_t)n) {
        size_t i = A328764_done;
        uint32_t L = A328764_key((idx_t)i, key);
        uint32_t v = A328764_lookup(key, L);
        if (i == A328764_rcap) {
            size_t nc = A328764_rcap ? A328764_rcap * 2 : 1024;
            A328764_rgs = (uint32_t *)realloc(A328764_rgs, nc * sizeof(uint32_t));
            A328764_rcap = nc;
        }
        A328764_rgs[i] = v;
        A328764_done++;
    }
    return (seq_t)A328764_rgs[(size_t)n];
}
