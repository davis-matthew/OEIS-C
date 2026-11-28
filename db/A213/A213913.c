/*
 * A213913  Inverse permutation of A213912.
 * https://oeis.org/A213913
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A213912(k) = n; A213912: b(1)=1,
 *            b(n)=floor(sqrt(b(n-1))) if not already present, else 3*b(n-1).
 *            Computed by generating A213912 until n appears
 * Range:     u8 n <= 6, u16 n <= 49, u32 n <= 1129, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A213913_vals = NULL;
static size_t A213913_cnt = 0, A213913_cap = 0;
static size_t *A213913_tab = NULL;
static size_t A213913_tsz = 0;

static size_t A213913_hash(seq_t x)
{
    unsigned long long h = (unsigned long long)(x % (seq_t)2147483647);
    h *= 11400714819323198485ULL;
    return (size_t)(h >> 20);
}

static size_t A213913_find(seq_t x)
{
    size_t m = A213913_tsz - 1;
    size_t i = A213913_hash(x) & m;
    while (A213913_tab[i] != 0) {
        if (A213913_vals[A213913_tab[i] - 1] == x)
            return A213913_tab[i];
        i = (i + 1) & m;
    }
    return 0;
}

static void A213913_insert_slot(size_t pos)
{
    size_t m = A213913_tsz - 1;
    size_t i = A213913_hash(A213913_vals[pos - 1]) & m;
    while (A213913_tab[i] != 0)
        i = (i + 1) & m;
    A213913_tab[i] = pos;
}

static void A213913_grow_table(void)
{
    size_t nsz = A213913_tsz ? A213913_tsz * 2 : 1024;
    size_t *nt = (size_t *)calloc(nsz, sizeof(size_t));
    if (!nt) abort();
    free(A213913_tab);
    A213913_tab = nt;
    A213913_tsz = nsz;
    for (size_t p = 1; p <= A213913_cnt; ++p)
        A213913_insert_slot(p);
}

static seq_t A213913_fsqrt(seq_t x)
{
    if (x < 2) return x;
    seq_t r = x / 2 + 1;
    seq_t y = (r + x / r) / 2;
    while (y < r) {
        r = y;
        y = (r + x / r) / 2;
    }
    return r;
}

static void A213913_extend(void)
{
    if (A213913_tsz == 0) A213913_grow_table();
    if (A213913_cnt == 0) {
        A213913_cap = 1024;
        A213913_vals = mem_new(seq_t, A213913_cap);
        if (!A213913_vals) abort();
        A213913_vals[0] = (seq_t)1;
        A213913_cnt = 1;
        A213913_insert_slot(1);
        return;
    }
    if (A213913_cnt + 1 > A213913_cap) {
        size_t nc = A213913_cap * 2;
        seq_t *t = mem_resize(seq_t, A213913_vals, nc);
        if (!t) abort();
        A213913_vals = t;
        A213913_cap = nc;
    }
    if ((A213913_cnt + 1) * 2 > A213913_tsz) A213913_grow_table();
    seq_t prev = A213913_vals[A213913_cnt - 1];
    seq_t cand = A213913_fsqrt(prev);
    seq_t next = A213913_find(cand) ? prev * (seq_t)3 : cand;
    A213913_vals[A213913_cnt] = next;
    ++A213913_cnt;
    A213913_insert_slot(A213913_cnt);
}

seq_t a(idx_t n)
{
    seq_t target = (seq_t)n;
    if (A213913_cnt == 0) A213913_extend();
    for (;;) {
        if (A213913_tsz) {
            size_t p = A213913_find(target);
            if (p) return (seq_t)p;
        }
        A213913_extend();
    }
}
