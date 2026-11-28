/*
 * A057512  Permutation of natural numbers: rotations of all branches of the
 *          rooted plane trees encoded by A014486. (to opposite direction of
 *          A057511).
 * https://oeis.org/A057512
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index in A014486 of the Dyck word obtained from
 *            A014486(n) by recursively moving the last child of every node of
 *            the plane tree to the front (cyclic rotation of every branch
 *            list); computed by unranking/ranking via the A014486 list
 * Range:     u8 n <= 22, u16 n <= 70, u32 n <= 70, u64 n <= 70, u128 n <= 70,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 70 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A014486_cache = NULL;
static size_t A014486_cache_size = 0;
static size_t A014486_cache_cap = 0;
static idx_t A014486_next_k = 1;

static void A014486_ensure(size_t need)
{
    if (need <= A014486_cache_cap)
        return;
    size_t newcap = A014486_cache_cap ? A014486_cache_cap * 2 : 16;
    while (newcap < need)
        newcap <<= 1;
    seq_t *newptr = mem_resize(seq_t, A014486_cache, newcap);
    if (!newptr)
        return;
    A014486_cache = newptr;
    A014486_cache_cap = newcap;
}

static void A014486_gen(int L, int pos, int ones_used, int zeros_used, seq_t current)
{
    if (pos == L) {
        A014486_ensure(A014486_cache_size + 1);
        if (A014486_cache_cap >= A014486_cache_size + 1)
            A014486_cache[A014486_cache_size++] = current;
        return;
    }
    if (zeros_used < ones_used && zeros_used < L / 2)
        A014486_gen(L, pos + 1, ones_used, zeros_used + 1, current << 1);
    if (ones_used < L / 2)
        A014486_gen(L, pos + 1, ones_used + 1, zeros_used, (current << 1) | 1);
}

static seq_t A014486_a(idx_t n)
{
    if (A014486_cache_size == 0) {
        A014486_cache_cap = 16;
        A014486_cache = mem_new(seq_t, A014486_cache_cap);
        if (!A014486_cache)
            return (seq_t)0;
        A014486_cache[0] = (seq_t)0;
        A014486_cache_size = 1;
    }
    if ((idx_t)n < (idx_t)A014486_cache_size)
        return A014486_cache[n];
    while ((idx_t)n >= (idx_t)A014486_cache_size) {
        int k = (int)A014486_next_k;
        int L = 2 * k;
        A014486_gen(L, 1, 1, 0, (seq_t)1);
        ++A014486_next_k;
    }
    return A014486_cache[n];
}

static void A057512_rot(const int *b, int lo, int hi, int *out, int *pos);

/* emit child occupying b[s..e] (s is '1', e is matching '0'), rotated inside */
static void A057512_child(const int *b, int s, int e, int *out, int *pos)
{
    out[(*pos)++] = 1;
    A057512_rot(b, s + 1, e, out, pos);
    out[(*pos)++] = 0;
}

/* segment [lo,hi) is a forest; output it with last child moved to front */
static void A057512_rot(const int *b, int lo, int hi, int *out, int *pos)
{
    if (lo >= hi)
        return;
    int depth = 0, cs = lo, last = lo;
    for (int i = lo; i < hi; i++) {
        if (depth == 0)
            cs = i;
        depth += b[i] ? 1 : -1;
        if (depth == 0)
            last = cs;
    }
    /* find end of last child */
    int d = 0, le = last;
    for (int i = last; i < hi; i++) {
        d += b[i] ? 1 : -1;
        if (d == 0) { le = i; break; }
    }
    A057512_child(b, last, le, out, pos);
    int i = lo;
    while (i < last) {
        int dd = 0, e = i;
        for (int j = i; j < last; j++) {
            dd += b[j] ? 1 : -1;
            if (dd == 0) { e = j; break; }
        }
        A057512_child(b, i, e, out, pos);
        i = e + 1;
    }
}

seq_t a(idx_t n)
{
    seq_t w = A014486_a(n);
    if (w == 0)
        return (seq_t)0;

    int len = 0;
    seq_t t = w;
    while (t != 0) { len++; t >>= 1; }

    int *bits = (int *)malloc(sizeof(int) * (size_t)len);
    int *out = (int *)malloc(sizeof(int) * (size_t)len);
    if (!bits || !out) {
        free(bits);
        free(out);
        return (seq_t)0;
    }
    t = w;
    for (int i = len - 1; i >= 0; i--) {
        bits[i] = (int)(t & 1);
        t >>= 1;
    }
    int pos = 0;
    A057512_rot(bits, 0, len, out, &pos);

    seq_t v = 0;
    for (int i = 0; i < len; i++)
        v = (v << 1) | (seq_t)out[i];
    free(bits);
    free(out);

    /* binary search v in the sorted cache */
    size_t lo = 0, hi = A014486_cache_size;
    while (lo < hi) {
        size_t mid = lo + (hi - lo) / 2;
        if (A014486_cache[mid] < v)
            lo = mid + 1;
        else
            hi = mid;
    }
    return (seq_t)lo;
}
