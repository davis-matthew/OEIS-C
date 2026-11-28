/*
 * A322022  Lexicographically earliest such sequence a that a(i) = a(j) =>
 *          A305891(i) = A305891(j) and A319697(i) = A319697(j), for all i, j.
 * https://oeis.org/A322022
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = restricted growth sequence transform of [A007814(n),
 *            A046523(n), A319697(n)]; computed by scanning 1..n and ranking
 *            keys by first appearance
 * Range:     u8 n <= 537, u16 n <= 65537, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65537 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include "../utils/mem.h"

typedef struct {
    uint8_t v2;
    uint8_t len;
    uint8_t ex[20];
    uint64_t sum;
} key322022_t;

static key322022_t *A322022_list = NULL;
static size_t A322022_cap = 0;
static size_t A322022_cnt = 0;
static seq_t *A322022_cache = NULL;
static idx_t A322022_max = 0;

static seq_t A322022_rank(const key322022_t *k) {
    for (size_t i = 0; i < A322022_cnt; ++i) {
        const key322022_t *q = &A322022_list[i];
        if (q->v2 == k->v2 && q->len == k->len && q->sum == k->sum &&
            memcmp(q->ex, k->ex, k->len) == 0)
            return (seq_t)(i + 1);
    }
    if (A322022_cnt == A322022_cap) {
        size_t nc = A322022_cap ? A322022_cap * 2 : 64;
        A322022_list = (key322022_t *)realloc(A322022_list, nc * sizeof(key322022_t));
        A322022_cap = nc;
    }
    A322022_list[A322022_cnt++] = *k;
    return (seq_t)A322022_cnt;
}

static void A322022_key(uint64_t n, key322022_t *k) {
    memset(k, 0, sizeof(*k));
    uint64_t m = n;
    size_t idx = 0;
    uint8_t cnt = 0;
    uint64_t prod = 2;
    while ((m & 1ULL) == 0) { ++cnt; m >>= 1; }
    k->v2 = cnt;
    if (cnt > 0) k->ex[idx++] = cnt;
    for (uint64_t p = 3; p <= m / p; p += 2) {
        if (m % p != 0) continue;
        cnt = 0;
        while (m % p == 0) { ++cnt; m /= p; }
        k->ex[idx++] = cnt;
        prod *= (p + 1);
    }
    if (m > 1) { k->ex[idx++] = 1; prod *= (m + 1); }
    for (size_t i = 1; i < idx; ++i) {
        uint8_t key = k->ex[i];
        size_t j = i;
        while (j > 0 && k->ex[j - 1] < key) { k->ex[j] = k->ex[j - 1]; --j; }
        k->ex[j] = key;
    }
    k->len = (uint8_t)idx;
    k->sum = (k->v2 == 0) ? 0 : prod;
}

seq_t a(idx_t n) {
    if (n == 0) return 0;
    if (n > A322022_max) {
        A322022_cache = mem_resize(seq_t, A322022_cache, n + 1);
        for (idx_t i = A322022_max + 1; i <= n; ++i) {
            key322022_t k;
            A322022_key((uint64_t)i, &k);
            A322022_cache[i] = A322022_rank(&k);
        }
        A322022_max = n;
    }
    return A322022_cache[n];
}
