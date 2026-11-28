/*
 * A286547  Restricted growth sequence of A286546 (A006068(n) - n).
 * https://oeis.org/A286547
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence of b(n) = A006068(n) - n, i.e.
 *            a(n) = 1 + (number of distinct values among b(0..n-1) that first
 *            appeared before the first occurrence of b(n)); computed
 *            incrementally with a hash table
 * Range:     u8 n <= 451, u16 n <= 65535, u32 n <= 65535, u64 n <= 65535,
 *            u128 n <= 65535, big any n
 * Validated: full, pass, 65536 terms through n = 65535 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    uint64_t mag;
    int neg;
    uint64_t id; /* 0 = empty */
} A286547_slot;

static A286547_slot *A286547_tab = NULL;
static uint64_t A286547_cap = 0;
static uint64_t A286547_distinct = 0;
static uint64_t *A286547_ids = NULL;
static uint64_t A286547_count = 0;
static uint64_t A286547_idcap = 0;

static uint64_t A286547_hash(uint64_t mag, int neg)
{
    uint64_t h = mag * 0x9E3779B97F4A7C15ULL + (uint64_t)neg * 0xC2B2AE3D27D4EB4FULL;
    h ^= h >> 29;
    h *= 0xBF58476D1CE4E5B9ULL;
    h ^= h >> 32;
    return h;
}

static void A286547_insert_raw(A286547_slot *tab, uint64_t cap, uint64_t mag, int neg, uint64_t id)
{
    uint64_t i = A286547_hash(mag, neg) & (cap - 1);
    while (tab[i].id != 0) i = (i + 1) & (cap - 1);
    tab[i].mag = mag;
    tab[i].neg = neg;
    tab[i].id = id;
}

static void A286547_grow(void)
{
    uint64_t ncap = A286547_cap ? A286547_cap * 2 : 1024;
    A286547_slot *nt = (A286547_slot *)calloc((size_t)ncap, sizeof(A286547_slot));
    uint64_t i;
    for (i = 0; i < A286547_cap; i++) {
        if (A286547_tab[i].id)
            A286547_insert_raw(nt, ncap, A286547_tab[i].mag, A286547_tab[i].neg, A286547_tab[i].id);
    }
    free(A286547_tab);
    A286547_tab = nt;
    A286547_cap = ncap;
}

static uint64_t A286547_lookup(uint64_t mag, int neg)
{
    uint64_t i;
    if (A286547_cap == 0 || (A286547_distinct + 1) * 2 > A286547_cap) A286547_grow();
    i = A286547_hash(mag, neg) & (A286547_cap - 1);
    while (A286547_tab[i].id != 0) {
        if (A286547_tab[i].mag == mag && A286547_tab[i].neg == neg)
            return A286547_tab[i].id;
        i = (i + 1) & (A286547_cap - 1);
    }
    A286547_distinct++;
    A286547_tab[i].mag = mag;
    A286547_tab[i].neg = neg;
    A286547_tab[i].id = A286547_distinct;
    return A286547_distinct;
}

static uint64_t A286547_gray_inv(uint64_t n)
{
    uint64_t r = n, s = n;
    while (s > 0) {
        s >>= 1;
        r ^= s;
    }
    return r;
}

seq_t a(idx_t n)
{
    while (A286547_count <= (uint64_t)n) {
        uint64_t k = A286547_count;
        uint64_t g = A286547_gray_inv(k);
        uint64_t mag;
        int neg;
        uint64_t id;
        if (g >= k) { mag = g - k; neg = 0; }
        else        { mag = k - g; neg = 1; }
        id = A286547_lookup(mag, neg);
        if (A286547_count >= A286547_idcap) {
            uint64_t nc = A286547_idcap ? A286547_idcap * 2 : 1024;
            A286547_ids = (uint64_t *)realloc(A286547_ids, (size_t)(nc * sizeof(uint64_t)));
            A286547_idcap = nc;
        }
        A286547_ids[A286547_count++] = id;
    }
    return (seq_t)A286547_ids[(uint64_t)n];
}
