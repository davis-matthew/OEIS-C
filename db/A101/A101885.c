/*
 * A101885  Natural numbers excluding A101884.
 * https://oeis.org/A101885
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th natural number not in A101884; A101884 is built
 *            greedily (a(1)=1, each term the smallest larger integer such
 *            that no index-midpoint term equals the average of its two outer
 *            terms); this is a search
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static seq_t *A101884_s = NULL;
static size_t A101884_cap = 0;
static size_t A101884_size = 0;

static void A101884_extend(void)
{
    if (!A101884_s) {
        A101884_s = mem_new(seq_t, 16);
        A101884_cap = 16;
    }
    if (A101884_size == A101884_cap) {
        A101884_s = mem_resize(seq_t, A101884_s, A101884_cap * 2);
        A101884_cap *= 2;
    }
    if (A101884_size == 0) {
        A101884_s[0] = (seq_t)1;
        A101884_size = 1;
        return;
    }
    size_t size = A101884_size;
    seq_t cand = A101884_s[size - 1] + (seq_t)1;
    size_t new_idx = size + 1;
    for (;;) {
        bool ok = true;
        for (size_t i = 1; i <= size; ++i) {
            if (((i + new_idx) & 1) == 0) {
                size_t j = (i + new_idx) >> 1;
                seq_t d1 = A101884_s[j - 1] - A101884_s[i - 1];
                seq_t d2 = cand - A101884_s[j - 1];
                if (d1 == d2) { ok = false; break; }
            }
        }
        if (ok) break;
        ++cand;
    }
    A101884_s[size] = cand;
    A101884_size = size + 1;
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    for (;;) {
        if (A101884_size > 0) {
            seq_t last = A101884_s[A101884_size - 1];
            if (last - (seq_t)A101884_size >= N)
                break;
        }
        A101884_extend();
    }
    seq_t prev = 0;
    seq_t g = 0;
    for (size_t k = 0; k < A101884_size; ++k) {
        seq_t gap = A101884_s[k] - prev - 1;
        if (g + gap >= N)
            return prev + (N - g);
        g += gap;
        prev = A101884_s[k];
    }
    return prev + (N - g);
}
