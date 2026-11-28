/*
 * A218787  a(n) = A014486-index for the n-th tendril of infinite beanstalk
 *          (A213730(n)), with the "lesser numbers to the left side"
 *          construction.
 * https://oeis.org/A218787
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A014486-index of the full binary tree of the n-th tendril
 *            root (A213730(n)) in the infinite beanstalk (parent = A011371),
 *            encoded as D(T)=1 D(left) 0 D(right) with lesser child on the
 *            left; computed by tree search and Dyck-word ranking
 * Range:     u8 n <= 212, u16 n <= 388, u32 n <= 702, u64 n <= 2465,
 *            u128 n <= 8687, big any n
 * Validated: full, pass, 8727 terms through n = 8727 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

static unsigned A218787_pop(uint64_t x)
{
    unsigned c = 0;
    while (x) { c += (unsigned)(x & 1U); x >>= 1; }
    return c;
}

/* find children (2j, 2j+1) of node m, where 2j - popcount(j) == m */
static int A218787_child(uint64_t m, uint64_t *c)
{
    uint64_t j = (m + 1) / 2;
    for (;; j++) {
        uint64_t g = 2 * j - A218787_pop(j);
        if (g == m) { *c = 2 * j; return 1; }
        if (g > m) return 0;
    }
}

/* subtree size, capped: returns > cap if larger */
static uint64_t A218787_size(uint64_t m, uint64_t cap)
{
    uint64_t c, s = 1;
    if (!A218787_child(m, &c)) return 1;
    s += A218787_size(c, cap);
    if (s > cap) return s;
    s += A218787_size(c + 1, cap);
    return s;
}

#define A218787_BUF 65536
static unsigned char A218787_w[A218787_BUF];
static size_t A218787_wl;

static void A218787_enc(uint64_t m)
{
    uint64_t c;
    if (!A218787_child(m, &c)) return;
    if (A218787_wl < A218787_BUF) A218787_w[A218787_wl++] = 1;
    A218787_enc(c);
    if (A218787_wl < A218787_BUF) A218787_w[A218787_wl++] = 0;
    A218787_enc(c + 1);
}

static seq_t A218787_index(uint64_t root)
{
    size_t L, W, r, h, i;
    seq_t *cnt, res;
    long hh;
    A218787_wl = 0;
    A218787_enc(root);
    L = A218787_wl;
    if (L == 0) return (seq_t)0;
    W = L + 2;
    cnt = mem_new(seq_t, (L + 1) * W);
    cnt[0] = (seq_t)1;
    for (r = 1; r <= L; r++) {
        for (h = 0; h <= L; h++) {
            seq_t v = cnt[(r - 1) * W + h + 1];
            if (h > 0) v += cnt[(r - 1) * W + h - 1];
            cnt[r * W + h] = v;
        }
    }
    res = (seq_t)0;
    for (i = 0; i < L / 2; i++) res += cnt[(2 * i) * W + 0];
    hh = 0;
    for (i = 0; i < L; i++) {
        size_t rem = L - i;
        if (A218787_w[i]) {
            if (hh > 0) res += cnt[(rem - 1) * W + (size_t)(hh - 1)];
            hh++;
        } else {
            hh--;
        }
    }
    mem_free(cnt);
    return res;
}

static seq_t *A218787_cache = NULL;
static size_t A218787_n = 0, A218787_cap = 0;
static uint64_t A218787_trunk = 1;

seq_t a(idx_t n)
{
    while (A218787_n < (size_t)n) {
        uint64_t c, tend, nxt;
        uint64_t cap = 64;
        if (!A218787_child(A218787_trunk, &c)) return (seq_t)0;
        for (;;) {
            if (A218787_size(c, cap) <= cap) { tend = c; nxt = c + 1; break; }
            if (A218787_size(c + 1, cap) <= cap) { tend = c + 1; nxt = c; break; }
            cap *= 2;
        }
        if (A218787_n == A218787_cap) {
            size_t nc = A218787_cap ? A218787_cap * 2 : 64;
            seq_t *p = mem_resize(seq_t, A218787_cache, nc);
            if (!p) return (seq_t)0;
            A218787_cache = p;
            A218787_cap = nc;
        }
        A218787_cache[A218787_n++] = A218787_index(tend);
        A218787_trunk = nxt;
    }
    return A218787_cache[(size_t)n - 1];
}
