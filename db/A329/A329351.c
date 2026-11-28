/*
 * A329351  Lexicographically earliest infinite sequence such that a(i) = a(j)
 *          => A329350(i) = A329350(j) for all i, j.
 * https://oeis.org/A329351
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth transform of A329350, where A329350(n)
 *            = Product_{p|n} A276086(n/p); computed by comparing exponent
 *            vectors (primorial-base digit sums) via a hash table
 * Range:     u8 n <= 351, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

typedef struct { uint64_t k0, k1, id; } A329351_ent;

static A329351_ent *A329351_tab = 0;
static size_t A329351_cap = 0, A329351_cnt = 0;
static uint64_t *A329351_res = 0;
static size_t A329351_resn = 0, A329351_rescap = 0;

static const unsigned A329351_pr[16] = {2,3,5,7,11,13,17,19,23,29,31,37,41,43,47,53};

static size_t A329351_h(uint64_t a, uint64_t b, size_t mask)
{
    uint64_t x = a * 0x9E3779B97F4A7C15ULL ^ (b + 0x7F4A7C15ULL) * 0xC2B2AE3D27D4EB4FULL;
    x ^= x >> 29; x *= 0xBF58476D1CE4E5B9ULL; x ^= x >> 32;
    return (size_t)x & mask;
}

static void A329351_grow(void)
{
    size_t ncap = A329351_cap ? A329351_cap * 2 : 1024;
    A329351_ent *nt = (A329351_ent *)calloc(ncap, sizeof(A329351_ent));
    for (size_t i = 0; i < A329351_cap; i++) {
        if (A329351_tab[i].id) {
            size_t j = A329351_h(A329351_tab[i].k0, A329351_tab[i].k1, ncap - 1);
            while (nt[j].id) j = (j + 1) & (ncap - 1);
            nt[j] = A329351_tab[i];
        }
    }
    free(A329351_tab);
    A329351_tab = nt;
    A329351_cap = ncap;
}

static void A329351_digits(uint64_t m, unsigned *v)
{
    int k = 0;
    while (m > 0 && k < 16) {
        v[k] += (unsigned)(m % A329351_pr[k]);
        m /= A329351_pr[k];
        k++;
    }
}

static uint64_t A329351_class(uint64_t n)
{
    unsigned v[16];
    memset(v, 0, sizeof(v));
    uint64_t m = n;
    for (uint64_t p = 2; p <= m / p; p++) {
        if (m % p == 0) {
            A329351_digits(n / p, v);
            while (m % p == 0) m /= p;
        }
    }
    if (m > 1) A329351_digits(n / m, v);

    uint64_t k0 = 0, k1 = 0;
    for (int i = 0; i < 8; i++) {
        k0 |= ((uint64_t)(v[i] & 255)) << (8 * i);
        k1 |= ((uint64_t)(v[i + 8] & 255)) << (8 * i);
    }
    if ((A329351_cnt + 1) * 2 > A329351_cap) A329351_grow();
    size_t j = A329351_h(k0, k1, A329351_cap - 1);
    while (A329351_tab[j].id) {
        if (A329351_tab[j].k0 == k0 && A329351_tab[j].k1 == k1)
            return A329351_tab[j].id;
        j = (j + 1) & (A329351_cap - 1);
    }
    A329351_cnt++;
    A329351_tab[j].k0 = k0;
    A329351_tab[j].k1 = k1;
    A329351_tab[j].id = A329351_cnt;
    return A329351_cnt;
}

seq_t a(idx_t n)
{
    while (A329351_resn < (size_t)n) {
        if (A329351_resn >= A329351_rescap) {
            size_t nc = A329351_rescap ? A329351_rescap * 2 : 1024;
            A329351_res = (uint64_t *)realloc(A329351_res, nc * sizeof(uint64_t));
            A329351_rescap = nc;
        }
        A329351_res[A329351_resn] = A329351_class((uint64_t)A329351_resn + 1);
        A329351_resn++;
    }
    return (seq_t)A329351_res[(size_t)n - 1];
}
