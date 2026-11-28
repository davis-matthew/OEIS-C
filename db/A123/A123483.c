/*
 * A123483  Second order Recamán's sequence: a(0) = 0; for n > 0, a(n) =
 *          a(n-1) - A005132(n) if that number is positive and not already in
 *          the sequence, otherwise a(n-1) + A005132(n).
 * https://oeis.org/A123483
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(0) = 0; a(n) = a(n-1) - A005132(n) if that is positive and not
 *            already in the sequence, else a(n-1) + A005132(n); A005132(0) =
 *            0, A005132(n) = A005132(n-1) - n if nonnegative and new, else
 *            A005132(n-1) + n. Computed by incremental simulation with hash
 *            sets
 * Range:     u8 n <= 64, u16 n <= 5276, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10001 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

typedef struct {
    seq_t *keys;
    unsigned char *used;
    size_t cap;
    size_t cnt;
} A123483_set;

static size_t A123483_hash(seq_t x, size_t cap) {
    unsigned long long k = (unsigned long long)x;
    unsigned long long h = k * 0x9E3779B97F4A7C15ULL;
    h ^= h >> 32;
    return (size_t)(h & (unsigned long long)(cap - 1));
}

static bool A123483_has(const A123483_set *s, seq_t x) {
    if (s->cap == 0) return false;
    size_t i = A123483_hash(x, s->cap);
    while (s->used[i]) {
        if (s->keys[i] == x) return true;
        i = (i + 1) & (s->cap - 1);
    }
    return false;
}

static void A123483_raw_insert(A123483_set *s, seq_t x) {
    size_t i = A123483_hash(x, s->cap);
    while (s->used[i]) {
        if (s->keys[i] == x) return;
        i = (i + 1) & (s->cap - 1);
    }
    s->used[i] = 1;
    s->keys[i] = x;
    s->cnt++;
}

static void A123483_add(A123483_set *s, seq_t x) {
    if (s->cap == 0 || (s->cnt + 1) * 2 > s->cap) {
        size_t ncap = s->cap ? s->cap * 2 : 1024;
        A123483_set t;
        t.keys = mem_new(seq_t, ncap);
        t.used = mem_new(unsigned char, ncap);
        t.cap = ncap;
        t.cnt = 0;
        for (size_t i = 0; i < s->cap; i++) {
            if (s->used[i]) A123483_raw_insert(&t, s->keys[i]);
        }
        if (s->cap) {
            mem_free(s->keys);
            mem_free(s->used);
        }
        *s = t;
    }
    A123483_raw_insert(s, x);
}

seq_t a(idx_t n) {
    static seq_t *A = NULL;
    static seq_t *R = NULL;
    static idx_t len = 0;
    static idx_t cap = 0;
    static A123483_set S1 = {NULL, NULL, 0, 0};
    static A123483_set S2 = {NULL, NULL, 0, 0};

    if (len == 0) {
        cap = 1024;
        A = mem_new(seq_t, cap);
        R = mem_new(seq_t, cap);
        A[0] = 0;
        R[0] = 0;
        A123483_add(&S1, (seq_t)0);
        A123483_add(&S2, (seq_t)0);
        len = 1;
    }
    if (n < len) return A[n];

    if (n + 1 > cap) {
        idx_t ncap = cap;
        while (ncap < n + 1) ncap *= 2;
        A = mem_resize(seq_t, A, ncap);
        R = mem_resize(seq_t, R, ncap);
        cap = ncap;
    }

    for (idx_t i = len; i <= n; i++) {
        seq_t is = (seq_t)i;
        seq_t pr = R[i - 1];
        seq_t r;
        if (pr >= is) {
            seq_t c = pr - is;
            if (A123483_has(&S1, c)) r = pr + is;
            else r = c;
        } else {
            r = pr + is;
        }
        R[i] = r;
        A123483_add(&S1, r);

        seq_t pa = A[i - 1];
        seq_t v;
        if (pa > r) {
            seq_t c = pa - r;
            if (A123483_has(&S2, c)) v = pa + r;
            else v = c;
        } else {
            v = pa + r;
        }
        A[i] = v;
        A123483_add(&S2, v);
    }
    len = n + 1;
    return A[n];
}
