/*
 * A030720  a(n) is the least k such that s(k) = n, where s = A030717.
 * https://oeis.org/A030720
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, more
 * Formula:   a(n) = least k such that A030717(k) = n; computed by simulating
 *            the A030717 process (tracking only value frequencies) and
 *            recording the first position of each value
 * Range:     u8 n <= 1, u16 n <= 40, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 40 terms through n = 40 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

typedef struct {
    seq_t *keys;
    seq_t *counts;
    size_t cap, mask, size;
} A030720_Map;

typedef struct { seq_t key; seq_t count; } A030720_KV;

static int A030720_cmp(const void *a, const void *b)
{
    const A030720_KV *x = (const A030720_KV*)a;
    const A030720_KV *y = (const A030720_KV*)b;
    return (x->key < y->key) ? -1 : (x->key > y->key);
}

static void A030720_rehash(A030720_Map *m, size_t nc)
{
    seq_t *nk = mem_new(seq_t, nc);
    seq_t *ncn = mem_new(seq_t, nc);
    size_t nm = nc - 1;
    for (size_t i = 0; i < m->cap; ++i) {
        if (m->keys[i] != 0) {
            size_t h = (size_t)((uint64_t)m->keys[i]) & nm;
            while (nk[h] != 0) h = (h + 1) & nm;
            nk[h] = m->keys[i];
            ncn[h] = m->counts[i];
        }
    }
    mem_free(m->keys);
    mem_free(m->counts);
    m->keys = nk; m->counts = ncn; m->cap = nc; m->mask = nm;
}

static void A030720_inc(A030720_Map *m, seq_t key)
{
    size_t h = (size_t)((uint64_t)key) & m->mask;
    while (m->keys[h] != 0) {
        if (m->keys[h] == key) { m->counts[h] += 1; return; }
        h = (h + 1) & m->mask;
    }
    m->keys[h] = key;
    m->counts[h] = 1;
    m->size++;
    if (m->size > m->cap / 2) A030720_rehash(m, m->cap << 1);
}

#define A030720_LIM 4096

seq_t a(idx_t n)
{
    static bool init_done = false;
    static seq_t first[A030720_LIM + 1];
    static seq_t list_len = 0;
    static A030720_Map map;
    static A030720_KV *kv = NULL;
    static size_t kv_cap = 0;

    if (n < 1 || n > A030720_LIM) return (seq_t)0;

    if (!init_done) {
        for (size_t i = 0; i <= A030720_LIM; ++i) first[i] = (seq_t)0;
        map.cap = 1 << 10;
        map.mask = map.cap - 1;
        map.size = 0;
        map.keys = mem_new(seq_t, map.cap);
        map.counts = mem_new(seq_t, map.cap);
        kv_cap = 1024;
        kv = mem_new(A030720_KV, kv_cap);
        A030720_inc(&map, (seq_t)1);
        list_len = 1;
        first[1] = (seq_t)1;
        init_done = true;
    }

    while (first[n] == (seq_t)0) {
        if (map.size > kv_cap) {
            kv_cap = map.size * 2;
            kv = mem_resize(A030720_KV, kv, kv_cap);
        }
        size_t len = 0;
        for (size_t i = 0; i < map.cap; ++i) {
            if (map.keys[i] != 0) {
                kv[len].key = map.keys[i];
                kv[len].count = map.counts[i];
                ++len;
            }
        }
        mem_qsort(kv, len, sizeof(A030720_KV), A030720_cmp);
        for (size_t i = 0; i < len; ++i) {
            list_len++;
            seq_t c = kv[i].count;
            if (c <= (seq_t)A030720_LIM && first[(size_t)c] == (seq_t)0)
                first[(size_t)c] = list_len;
            A030720_inc(&map, c);
        }
    }
    return first[n];
}
