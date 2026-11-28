/*
 * A358386  Distinct values of A030717 in order of appearance.
 * https://oeis.org/A358386
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th distinct value of A030717 in order of first
 *            appearance; A030717 is built by the stage procedure (append the
 *            frequencies of the distinct values of list 1, taken in ascending
 *            order, to list 1), with a(1)=1
 * Range:     u8 n <= 53, u16 n <= 1009, u32 n <= 2000, u64 n <= 2000,
 *            u128 n <= 2000, big any n
 * Validated: full, pass, 2000 terms through n = 2000 (2026-11-26)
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
    size_t cap;
    size_t mask;
    size_t size;
} A358386_Map;

static inline uint64_t A358386_hash(seq_t x)
{
    return (uint64_t)x;
}

static void A358386_map_init(A358386_Map *m)
{
    m->cap = 1 << 12;
    m->mask = m->cap - 1;
    m->size = 0;
    m->keys = mem_new(seq_t, m->cap);
    m->counts = mem_new(seq_t, m->cap);
}

static void A358386_map_rehash(A358386_Map *m, size_t new_cap)
{
    seq_t *nk = mem_new(seq_t, new_cap);
    seq_t *nc = mem_new(seq_t, new_cap);
    size_t nm = new_cap - 1;
    for (size_t i = 0; i < m->cap; ++i) {
        if (m->keys[i] != 0) {
            uint64_t h = A358386_hash(m->keys[i]) & nm;
            while (nk[h] != 0) h = (h + 1) & nm;
            nk[h] = m->keys[i];
            nc[h] = m->counts[i];
        }
    }
    mem_free(m->keys);
    mem_free(m->counts);
    m->keys = nk;
    m->counts = nc;
    m->cap = new_cap;
    m->mask = nm;
}

/* returns true if key was newly inserted */
static bool A358386_map_increment(A358386_Map *m, seq_t key)
{
    uint64_t h = A358386_hash(key) & m->mask;
    while (m->keys[h] != 0) {
        if (m->keys[h] == key) {
            m->counts[h] += 1;
            return false;
        }
        h = (h + 1) & m->mask;
    }
    m->keys[h] = key;
    m->counts[h] = 1;
    m->size++;
    if (m->size > m->cap / 2) A358386_map_rehash(m, m->cap << 1);
    return true;
}

typedef struct { seq_t key; seq_t count; } A358386_KV;

static int A358386_cmp_KV(const void *a, const void *b)
{
    const A358386_KV *x = (const A358386_KV *)a;
    const A358386_KV *y = (const A358386_KV *)b;
    return (x->key < y->key) ? -1 : (x->key > y->key);
}

seq_t a(idx_t n)
{
    static bool init_done = false;
    static size_t list_len = 0;
    static A358386_Map map;
    static A358386_KV *kv_buf = NULL;
    static size_t kv_cap = 0;
    static seq_t *dist = NULL;
    static size_t dcount = 0, dcap = 0;

    if (!init_done) {
        dcap = 128;
        dist = mem_new(seq_t, dcap);
        A358386_map_init(&map);
        A358386_map_increment(&map, (seq_t)1);
        dist[0] = (seq_t)1;
        dcount = 1;
        list_len = 1;
        kv_cap = 1024;
        kv_buf = mem_new(A358386_KV, kv_cap);
        init_done = true;
    }

    while (dcount < (size_t)n) {
        if (map.size > kv_cap) {
            kv_cap = map.size * 2;
            kv_buf = mem_resize(A358386_KV, kv_buf, kv_cap);
        }
        size_t kv_len = 0;
        for (size_t i = 0; i < map.cap; ++i) {
            if (map.keys[i] != 0) {
                kv_buf[kv_len].key = map.keys[i];
                kv_buf[kv_len].count = map.counts[i];
                ++kv_len;
            }
        }
        mem_qsort(kv_buf, kv_len, sizeof(A358386_KV), A358386_cmp_KV);

        for (size_t i = 0; i < kv_len; ++i) {
            seq_t c = kv_buf[i].count;
            list_len++;
            if (A358386_map_increment(&map, c)) {
                if (dcount >= dcap) {
                    dcap <<= 1;
                    dist = mem_resize(seq_t, dist, dcap);
                }
                dist[dcount++] = c;
            }
        }
    }

    return dist[n - 1];
}
