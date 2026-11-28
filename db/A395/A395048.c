/*
 * A395048  Odd terms of A084451.
 * https://oeis.org/A395048
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A084451(A395049(n)), i.e. the n-th odd term of A084451,
 *            where A084451(0) = 7 and A084451(k) = A084451(k-1)/2 if that is
 *            even, else (A084451(k-1)-1)/2 + 2^e with e the least value
 *            giving a new term with >= 3 one-bits; computed by direct
 *            simulation
 * Range:     u8 n <= 35, u16 n <= 369, u32 n <= 3613, u64 n <= 22697,
 *            u128 n <= 22697, big any n
 * Validated: full, pass, 22697 terms through n = 22697 (2026-11-26)
 * Helpers:   mem, pow2
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/pow2.h"
#include "../utils/mem.h"

static seq_t *OT_terms = NULL;
static size_t OT_len = 0, OT_cap = 0;
static seq_t *OT_odd = NULL;
static size_t OT_ocnt = 0, OT_ocap = 0;
static uint32_t *OT_tab = NULL;
static size_t OT_tcap = 0;

static size_t OT_hash(seq_t x)
{
    uint64_t lo = (uint64_t)(unsigned long long)(x & (seq_t)0xFFFFFFFFu);
    seq_t y = (x >> 16) >> 16;
    uint64_t mid = (uint64_t)(unsigned long long)(y & (seq_t)0xFFFFFFFFu);
    uint64_t h = lo * 0x9E3779B97F4A7C15ULL ^ (mid + 0x7F4A7C15ULL) * 0xC2B2AE3D27D4EB4FULL;
    h ^= h >> 29;
    h *= 0xBF58476D1CE4E5B9ULL;
    h ^= h >> 32;
    return (size_t)h;
}

static bool OT_find(seq_t x)
{
    size_t m = OT_tcap - 1;
    size_t p = OT_hash(x) & m;
    while (OT_tab[p])
    {
        if (OT_terms[OT_tab[p] - 1] == x) return true;
        p = (p + 1) & m;
    }
    return false;
}

static void OT_tab_insert(size_t idx)
{
    size_t m = OT_tcap - 1;
    size_t p = OT_hash(OT_terms[idx]) & m;
    while (OT_tab[p]) p = (p + 1) & m;
    OT_tab[p] = (uint32_t)(idx + 1);
}

static int OT_pop(seq_t x)
{
    int c = 0;
    while (x != 0)
    {
        x &= x - (seq_t)1;
        c++;
    }
    return c;
}

static void OT_push(seq_t v)
{
    if (OT_len + 1 > OT_cap)
    {
        size_t nc = OT_cap ? OT_cap * 2 : 1024;
        seq_t *t = mem_resize(seq_t, OT_terms, nc);
        if (!t) exit(EXIT_FAILURE);
        OT_terms = t;
        OT_cap = nc;
    }
    if ((OT_len + 1) * 2 > OT_tcap)
    {
        size_t nt = OT_tcap ? OT_tcap * 2 : 4096;
        free(OT_tab);
        OT_tab = (uint32_t *)calloc(nt, sizeof(uint32_t));
        if (!OT_tab) exit(EXIT_FAILURE);
        OT_tcap = nt;
        for (size_t i = 0; i < OT_len; ++i) OT_tab_insert(i);
    }
    OT_terms[OT_len] = v;
    OT_tab_insert(OT_len);
    if ((v & (seq_t)1) != 0)
    {
        if (OT_ocnt + 1 > OT_ocap)
        {
            size_t nc = OT_ocap ? OT_ocap * 2 : 1024;
            seq_t *t = mem_resize(seq_t, OT_odd, nc);
            if (!t) exit(EXIT_FAILURE);
            OT_odd = t;
            OT_ocap = nc;
        }
        OT_odd[OT_ocnt++] = v;
    }
    OT_len++;
}

seq_t a(idx_t n)
{
    if (OT_len == 0) OT_push((seq_t)7);
    while (OT_ocnt < (size_t)n)
    {
        seq_t prev = OT_terms[OT_len - 1];
        seq_t next;
        if ((prev & (seq_t)1) == 0)
        {
            next = prev >> 1;
        }
        else
        {
            seq_t base = (prev - (seq_t)1) >> 1;
            idx_t e = 0;
            next = base;
            while (e < 130)
            {
                seq_t cand = base + pow2(e);
                if (!OT_find(cand) && OT_pop(cand) >= 3)
                {
                    next = cand;
                    break;
                }
                ++e;
            }
        }
        OT_push(next);
    }
    return OT_odd[(size_t)n - 1];
}
