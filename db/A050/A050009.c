/*
 * A050009  a(n) = position of n in A050008.
 * https://oeis.org/A050009
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of n in A050008, found by generating A050008
 *            (a(1)=1; a(k)=floor(a(k-1)/2) if positive and unused, else
 *            6*a(k-1)) until n appears
 * Range:     u8 n <= 16, u16 n <= 43, u32 n <= 63, u64 n <= 63, u128 n <= 63,
 *            big any n
 * Validated: partial, pass, 63 terms through n = 63 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

static seq_t *A050008_vals = NULL;   /* 1-based values */
static size_t A050008_len = 0;
static size_t A050008_cap = 0;
static size_t *A050008_tab = NULL;   /* open addressing: index into vals, 0 = empty */
static size_t A050008_tcap = 0;
static bool A050008_failed = false;

static size_t A050008_hash(seq_t x)
{
    size_t h = (size_t)(x % 1000003);
    h = h * (size_t)2654435761u;
    h ^= h >> 15;
    return h;
}

static void A050008_tab_insert(size_t idx)
{
    size_t mask = A050008_tcap - 1;
    size_t h = A050008_hash(A050008_vals[idx]) & mask;
    while (A050008_tab[h] != 0)
        h = (h + 1) & mask;
    A050008_tab[h] = idx;
}

static size_t A050008_find(seq_t x)
{
    if (A050008_tcap == 0)
        return 0;
    size_t mask = A050008_tcap - 1;
    size_t h = A050008_hash(x) & mask;
    while (A050008_tab[h] != 0) {
        if (A050008_vals[A050008_tab[h]] == x)
            return A050008_tab[h];
        h = (h + 1) & mask;
    }
    return 0;
}

static void A050008_ensure(size_t need)
{
    if (need + 1 > A050008_cap) {
        size_t nc = A050008_cap ? A050008_cap * 2 : 256;
        while (nc < need + 1)
            nc *= 2;
        A050008_vals = mem_resize(seq_t, A050008_vals, nc);
        A050008_cap = nc;
    }
    if (need * 2 > A050008_tcap) {
        size_t nt = A050008_tcap ? A050008_tcap * 2 : 512;
        while (nt < need * 2)
            nt *= 2;
        free(A050008_tab);
        A050008_tab = (size_t *)calloc(nt, sizeof(size_t));
        A050008_tcap = nt;
        for (size_t i = 1; i <= A050008_len; ++i)
            A050008_tab_insert(i);
    }
}

static void A050008_step(void)
{
    if (A050008_len == 0) {
        A050008_ensure(1);
        A050008_vals[1] = (seq_t)1;
        A050008_len = 1;
        A050008_tab_insert(1);
        return;
    }
    A050008_ensure(A050008_len + 1);
    seq_t prev = A050008_vals[A050008_len];
    seq_t cand = prev / 2;
    seq_t next;
    if (cand > 0 && A050008_find(cand) == 0) {
        next = cand;
    } else {
        next = prev * 6;
        if (next / 6 != prev) {
            A050008_failed = true;
            return;
        }
    }
    A050008_len++;
    A050008_vals[A050008_len] = next;
    A050008_tab_insert(A050008_len);
}

seq_t a(idx_t n)
{
    if (n < 1)
        return (seq_t)0;
    seq_t target = (seq_t)n;
    for (;;) {
        size_t p = A050008_find(target);
        if (p != 0)
            return (seq_t)p;
        if (A050008_failed)
            return (seq_t)0;
        A050008_step();
    }
}
