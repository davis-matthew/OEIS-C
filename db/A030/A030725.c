/*
 * A030725  Numbers k such that A030717(k) = 3.
 * https://oeis.org/A030725
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k such that A030717(k) = 3; computed by generating
 *            the list A030717 round by round and scanning for 3s
 * Range:     u8 n <= 42, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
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
} A030725_Map;

typedef struct { seq_t key; seq_t count; } A030725_KV;

static bool         A030725_init = false;
static seq_t       *A030725_list = NULL;
static size_t       A030725_len = 0, A030725_lcap = 0;
static A030725_Map  A030725_map;
static A030725_KV  *A030725_kv = NULL;
static size_t       A030725_kvcap = 0;
static uint64_t    *A030725_pos = NULL;
static size_t       A030725_npos = 0, A030725_pcap = 0;
static size_t       A030725_scanned = 0;

static void A030725_rehash(A030725_Map *m, size_t new_cap)
{
    seq_t *nk = mem_new(seq_t, new_cap);
    seq_t *nc = mem_new(seq_t, new_cap);
    size_t nm = new_cap - 1;
    for (size_t i = 0; i < m->cap; ++i) {
        if (m->keys[i] != 0) {
            size_t h = (size_t)((uint64_t)m->keys[i]) & nm;
            while (nk[h] != 0) h = (h + 1) & nm;
            nk[h] = m->keys[i];
            nc[h] = m->counts[i];
        }
    }
    mem_free(m->keys);
    mem_free(m->counts);
    m->keys = nk; m->counts = nc; m->cap = new_cap; m->mask = nm;
}

static void A030725_increment(A030725_Map *m, seq_t key)
{
    size_t h = (size_t)((uint64_t)key) & m->mask;
    while (m->keys[h] != 0) {
        if (m->keys[h] == key) { m->counts[h] += 1; return; }
        h = (h + 1) & m->mask;
    }
    m->keys[h] = key;
    m->counts[h] = 1;
    m->size++;
    if (m->size > m->cap / 2) A030725_rehash(m, m->cap << 1);
}

static int A030725_cmp(const void *a, const void *b)
{
    const A030725_KV *x = (const A030725_KV *)a;
    const A030725_KV *y = (const A030725_KV *)b;
    return (x->key < y->key) ? -1 : (x->key > y->key);
}

static void A030725_setup(void)
{
    A030725_lcap = 128;
    A030725_list = mem_new(seq_t, A030725_lcap);
    A030725_list[0] = (seq_t)1;
    A030725_len = 1;
    A030725_map.cap = 1 << 15;
    A030725_map.mask = A030725_map.cap - 1;
    A030725_map.size = 0;
    A030725_map.keys = mem_new(seq_t, A030725_map.cap);
    A030725_map.counts = mem_new(seq_t, A030725_map.cap);
    A030725_increment(&A030725_map, (seq_t)1);
    A030725_kvcap = 1024;
    A030725_kv = mem_new(A030725_KV, A030725_kvcap);
    A030725_pcap = 1024;
    A030725_pos = (uint64_t *)malloc(A030725_pcap * sizeof(uint64_t));
    A030725_init = true;
}

static void A030725_round(void)
{
    A030725_Map *map = &A030725_map;
    if (map->size > A030725_kvcap) {
        A030725_kvcap = map->size * 2;
        A030725_kv = mem_resize(A030725_KV, A030725_kv, A030725_kvcap);
    }
    size_t n = 0;
    for (size_t i = 0; i < map->cap; ++i) {
        if (map->keys[i] != 0) {
            A030725_kv[n].key = map->keys[i];
            A030725_kv[n].count = map->counts[i];
            ++n;
        }
    }
    mem_qsort(A030725_kv, n, sizeof(A030725_KV), A030725_cmp);
    if (A030725_len + n > A030725_lcap) {
        size_t nc = A030725_lcap;
        while (nc < A030725_len + n) nc <<= 1;
        A030725_list = mem_resize(seq_t, A030725_list, nc);
        A030725_lcap = nc;
    }
    for (size_t i = 0; i < n; ++i) {
        A030725_list[A030725_len++] = A030725_kv[i].count;
        A030725_increment(map, A030725_kv[i].count);
    }
}

seq_t a(idx_t n)
{
    if (!A030725_init) A030725_setup();
    while (A030725_npos < (size_t)n) {
        while (A030725_scanned < A030725_len) {
            if (A030725_list[A030725_scanned] == (seq_t)3) {
                if (A030725_npos >= A030725_pcap) {
                    A030725_pcap *= 2;
                    A030725_pos = (uint64_t *)realloc(A030725_pos, A030725_pcap * sizeof(uint64_t));
                }
                A030725_pos[A030725_npos++] = (uint64_t)A030725_scanned + 1;
            }
            ++A030725_scanned;
        }
        if (A030725_npos < (size_t)n) A030725_round();
    }
    return (seq_t)A030725_pos[n - 1];
}
