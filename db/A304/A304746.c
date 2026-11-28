/*
 * A304746  Restricted growth sequence transform of A291760(n), formed from
 *          2-digits in ternary representation of A254103(n).
 * https://oeis.org/A304746
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, look
 * Formula:   a(n) = restricted growth sequence transform of A291760(n), where
 *            A291760(n) = A289814(A254103(n)); first distinct value -> 1,
 *            next new value -> 2, etc
 * Range:     u8 n <= 63, u16 n <= 2047, u32 n <= 65537, u64 n <= 65537,
 *            u128 n <= 65537, big any n
 * Validated: full, pass, 65538 terms through n = 65537 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t A304746_A254103(idx_t n)
{
    seq_t v = 0;
    if (n == 0) return v;
    int h = 63;
    while (!((n >> h) & 1)) h--;
    for (int i = h; i >= 0; i--) {
        if ((n >> i) & 1) {
            v = ((seq_t)3 * (v + (seq_t)1)) / (seq_t)2;
        } else {
            v = (seq_t)3 * v - (seq_t)1;
        }
    }
    return v;
}

static seq_t A304746_A291760(idx_t n)
{
    seq_t m = A304746_A254103(n);
    seq_t res = 0;
    unsigned pos = 0;
    while (m > 0) {
        if (m % 3 == 2)
            res |= ((seq_t)1 << pos);
        m /= 3;
        pos++;
    }
    return res;
}

seq_t a(idx_t n)
{
    static seq_t *keys = NULL;     /* sorted distinct values */
    static size_t *kid = NULL;     /* their ids */
    static size_t kcnt = 0, kcap = 0;
    static size_t *res = NULL;     /* computed terms */
    static size_t rcnt = 0, rcap = 0;

    size_t target = (size_t)n;
    if (target >= rcap) {
        size_t nc = rcap ? rcap : 16;
        while (nc <= target) nc <<= 1;
        size_t *nr = (size_t *)realloc(res, nc * sizeof(size_t));
        if (!nr) abort();
        res = nr;
        rcap = nc;
    }
    while (rcnt <= target) {
        seq_t v = A304746_A291760((idx_t)rcnt);
        size_t lo = 0, hi = kcnt;
        while (lo < hi) {
            size_t mid = lo + (hi - lo) / 2;
            if (keys[mid] < v) lo = mid + 1;
            else hi = mid;
        }
        size_t id;
        if (lo < kcnt && keys[lo] == v) {
            id = kid[lo];
        } else {
            if (kcnt >= kcap) {
                size_t nc = kcap ? kcap << 1 : 16;
                keys = mem_resize(seq_t, keys, nc);
                size_t *nk = (size_t *)realloc(kid, nc * sizeof(size_t));
                if (!keys || !nk) abort();
                kid = nk;
                kcap = nc;
            }
            for (size_t j = kcnt; j > lo; j--) {
                keys[j] = keys[j - 1];
                kid[j] = kid[j - 1];
            }
            id = kcnt + 1;
            keys[lo] = v;
            kid[lo] = id;
            kcnt++;
        }
        res[rcnt++] = id;
    }
    return (seq_t)res[target];
}
