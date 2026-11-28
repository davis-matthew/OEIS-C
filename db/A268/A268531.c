/*
 * A268531  Position of n in A268642 (or, inverse permutation to A268642).
 * https://oeis.org/A268531
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n in A268642, where A268642(1) = 1 and
 *            A268642(k+1) = ceiling(A268642(k)/2) unless already present,
 *            else 3*A268642(k); computed by generating A268642 with a hash
 *            set until n appears
 * Range:     u8 n <= 15, u16 n <= 477, u32 n <= 945, u64 n <= 945,
 *            u128 n <= 945, big any n
 * Validated: full, pass, 945 terms through n = 945 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *S_vals = NULL;
static size_t S_cap = 0, S_len = 0;
static size_t *S_tab = NULL;      /* stores index+1, 0 = empty */
static size_t S_tcap = 0;

static size_t S_hash(seq_t x)
{
    unsigned long long lo = (unsigned long long)(x & (seq_t)0xFFFF);
    unsigned long long hi = (unsigned long long)((x >> 8) & (seq_t)0xFFFF);
    unsigned long long m = (unsigned long long)((x >> 4) & (seq_t)0xFFFF);
    unsigned long long h = lo * 0x9E3779B1ULL + hi * 0x85EBCA6BULL + m * 0xC2B2AE35ULL;
    h ^= h >> 15;
    h *= 0x2C1B3C6DULL;
    h ^= h >> 13;
    return (size_t)h;
}

static void S_tab_insert(size_t idx)
{
    size_t mask = S_tcap - 1;
    size_t h = S_hash(S_vals[idx]) & mask;
    while (S_tab[h]) h = (h + 1) & mask;
    S_tab[h] = idx + 1;
}

static void S_rehash(size_t ncap)
{
    free(S_tab);
    S_tab = (size_t *)calloc(ncap, sizeof(size_t));
    S_tcap = ncap;
    for (size_t i = 0; i < S_len; ++i) S_tab_insert(i);
}

/* returns index+1 of value, or 0 if absent */
static size_t S_find(seq_t v)
{
    size_t mask = S_tcap - 1;
    size_t h = S_hash(v) & mask;
    while (S_tab[h]) {
        if (S_vals[S_tab[h] - 1] == v) return S_tab[h];
        h = (h + 1) & mask;
    }
    return 0;
}

static void S_push(seq_t v)
{
    if (S_len == S_cap) {
        size_t nc = S_cap ? S_cap * 2 : 1024;
        seq_t *nv = mem_new(seq_t, nc);
        for (size_t i = 0; i < S_len; ++i) nv[i] = S_vals[i];
        if (S_vals) mem_free(S_vals);
        S_vals = nv;
        S_cap = nc;
    }
    if (S_len * 2 >= S_tcap) S_rehash(S_tcap ? S_tcap * 2 : 4096);
    S_vals[S_len] = v;
    S_tab_insert(S_len);
    ++S_len;
}

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    if (S_len == 0) S_push((seq_t)1);
    seq_t target = (seq_t)n;
    for (;;) {
        size_t p = S_find(target);
        if (p) return (seq_t)p;
        seq_t prev = S_vals[S_len - 1];
        seq_t cand = (prev >> 1) + (prev & (seq_t)1);
        seq_t next = S_find(cand) ? (prev * (seq_t)3) : cand;
        S_push(next);
    }
}
