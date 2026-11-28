/*
 * A293273  a(n) is the smallest positive k <> n such that f(k) is divisible
 *          by f(n) where f = A005132, or 0 if no such k exists.
 * https://oeis.org/A293273
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = smallest k>=1, k<>n, with A005132(n) | A005132(k), else
 *            0; computed by search over Recaman's sequence
 * Range:     u8 n <= 18, u16 n <= 1261, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A293273_f = NULL;
static idx_t A293273_len = 0;
static unsigned char *A293273_vis = NULL;
static size_t A293273_vcap = 0;

static void A293273_mark(size_t v) {
    if (v >= A293273_vcap) {
        size_t nc = A293273_vcap ? A293273_vcap : 1024;
        while (nc <= v) nc *= 2;
        A293273_vis = (unsigned char *)realloc(A293273_vis, nc);
        memset(A293273_vis + A293273_vcap, 0, nc - A293273_vcap);
        A293273_vcap = nc;
    }
    A293273_vis[v] = 1;
}

static bool A293273_seen(size_t v) {
    return v < A293273_vcap && A293273_vis[v];
}

static void A293273_extend(idx_t m) {
    if (A293273_len >= m) return;
    if (A293273_f == NULL) {
        A293273_f = mem_new(seq_t, m);
        A293273_f[0] = 0;
        A293273_len = 1;
        A293273_mark(0);
    } else {
        A293273_f = mem_resize(seq_t, A293273_f, m);
    }
    for (idx_t i = A293273_len; i < m; i++) {
        seq_t prev = A293273_f[i - 1];
        seq_t is = (seq_t)i;
        seq_t val;
        if (prev >= is) {
            seq_t cand = prev - is;
            if (A293273_seen((size_t)(long long)cand)) val = prev + is;
            else val = cand;
        } else {
            val = prev + is;
        }
        A293273_f[i] = val;
        A293273_mark((size_t)(long long)val);
    }
    A293273_len = m;
}

seq_t a(idx_t n) {
    const idx_t LIMIT = 40000000;
    idx_t m = n + 1;
    if (m < 256) m = 256;
    idx_t k = 1;
    while (1) {
        A293273_extend(m);
        seq_t d = A293273_f[n];
        for (; k < m; k++) {
            if (k != n && A293273_f[k] % d == 0) return (seq_t)k;
        }
        if (m >= LIMIT) return 0;
        m *= 2;
        if (m > LIMIT) m = LIMIT;
    }
}
