/*
 * A048387  Squares resulting from procedure described in A048386.
 * https://oeis.org/A048387
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A048385(A048386(n)); search: the n-th k >= 0 whose
 *            digits-squared concatenation is a perfect square, and a(n) is
 *            that square
 * Range:     u8 n <= 12, u16 n <= 25, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

static bool A048387_is_sq(seq_t x, seq_t *root)
{
    if (x == 0) { return true; }
    seq_t lo = 1, hi = 1;
    while (hi <= x / hi) hi <<= 1;
    /* invariant: lo*lo <= x < hi*hi */
    while (hi - lo > 1) {
        seq_t mid = lo + (hi - lo) / 2;
        if (mid <= x / mid) lo = mid; else hi = mid;
    }
    if (root) *root = lo;
    return lo * lo == x;
}

static seq_t *A048387_terms = NULL;
static size_t A048387_cap = 0;
static size_t A048387_cnt = 0;
static idx_t A048387_next = 0;

static seq_t A048387_transform(idx_t n)
{
    unsigned char digs[40];
    int len = 0;
    idx_t t = n;
    do {
        digs[len++] = (unsigned char)(t % 10);
        t /= 10;
    } while (t);
    seq_t f = 0;
    for (int i = len - 1; i >= 0; --i) {
        unsigned d = digs[i];
        unsigned sq = d * d;
        f = f * (sq < 10 ? 10 : 100);
        f = f + sq;
    }
    return f;
}

seq_t a(idx_t n)
{
    while (A048387_cnt < (size_t)n) {
        seq_t f = A048387_transform(A048387_next);
        if (A048387_is_sq(f, NULL)) {
            if (A048387_cnt == A048387_cap) {
                size_t nc = A048387_cap ? A048387_cap * 2 : 16;
                seq_t *tmp = mem_resize(seq_t, A048387_terms, nc);
                if (!tmp) abort();
                A048387_terms = tmp;
                A048387_cap = nc;
            }
            A048387_terms[A048387_cnt++] = f;
        }
        A048387_next++;
    }
    return A048387_terms[n - 1];
}
