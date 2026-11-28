/*
 * A247879  Inverse permutation to A248025.
 * https://oeis.org/A247879
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = k such that A248025(k) = n; A248025 is generated greedily
 *            (smallest unused number whose first digit is the digital root of
 *            the previous term) until n appears
 * Range:     u8 n <= 48, u16 n <= 8998, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

static seq_t *A247879_seq = NULL;
static size_t A247879_len = 0, A247879_cap = 0;
static seq_t A247879_cand[10];

static seq_t A247879_next(int d, seq_t cur)
{
    seq_t nxt = cur + 1;
    seq_t p = 1;
    while (cur / p >= 10) p *= 10;
    if ((nxt / p) == (seq_t)d) return nxt;
    return (seq_t)d * p * 10;
}

static void A247879_push(seq_t v)
{
    if (A247879_len >= A247879_cap) {
        size_t nc = A247879_cap ? A247879_cap * 2 : 1024;
        seq_t *t = mem_resize(seq_t, A247879_seq, nc);
        if (!t) abort();
        A247879_seq = t;
        A247879_cap = nc;
    }
    A247879_seq[A247879_len++] = v;
}

seq_t a(idx_t n)
{
    if (A247879_len == 0) {
        A247879_push((seq_t)1);
        A247879_cand[1] = A247879_next(1, (seq_t)1);
        for (int d = 2; d <= 9; ++d) A247879_cand[d] = (seq_t)d;
    }
    seq_t target = (seq_t)n;
    for (size_t i = 0; i < A247879_len; ++i)
        if (A247879_seq[i] == target) return (seq_t)(i + 1);
    for (;;) {
        int d = (int)(A247879_seq[A247879_len - 1] % 9);
        if (d == 0) d = 9;
        seq_t val = A247879_cand[d];
        A247879_push(val);
        A247879_cand[d] = A247879_next(d, val);
        if (val == target) return (seq_t)A247879_len;
    }
}
