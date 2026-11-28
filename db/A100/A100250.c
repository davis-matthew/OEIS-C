/*
 * A100250  Positions where values change in A100144.
 * https://oeis.org/A100250
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, a(n) = a(n-1) + A100143(n-1), where A100143(1) = 1 and
 *            each A100143(k) = v is followed by v further terms, each larger
 *            than the previous by v (a(n) = 1 + partial sums of A100143)
 * Range:     u8 n <= 13, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

static seq_t *A100250_d = NULL;   /* A100143 terms */
static seq_t *A100250_s = NULL;   /* A100250 terms */
static idx_t A100250_dsize = 0, A100250_ssize = 0, A100250_cap = 0, A100250_blk = 1;

static void A100250_reserve(idx_t need) {
    if (A100250_cap < need) {
        idx_t nc = A100250_cap ? A100250_cap : 16;
        while (nc < need) nc <<= 1;
        A100250_d = mem_resize(seq_t, A100250_d, nc);
        A100250_s = mem_resize(seq_t, A100250_s, nc);
        A100250_cap = nc;
    }
}

seq_t a(idx_t n) {
    if (A100250_dsize == 0) {
        A100250_reserve(16);
        A100250_d[0] = (seq_t)1;
        A100250_dsize = 1;
        A100250_blk = 1;
        A100250_s[0] = (seq_t)1;
        A100250_ssize = 1;
    }
    while (A100250_dsize < n) {
        seq_t v = A100250_d[A100250_blk - 1];
        idx_t cnt = (idx_t)v;
        for (idx_t t = 0; t < cnt; ++t) {
            A100250_reserve(A100250_dsize + 1);
            A100250_d[A100250_dsize] = A100250_d[A100250_dsize - 1] + v;
            ++A100250_dsize;
        }
        ++A100250_blk;
    }
    while (A100250_ssize < n) {
        A100250_s[A100250_ssize] = A100250_s[A100250_ssize - 1] + A100250_d[A100250_ssize - 1];
        ++A100250_ssize;
    }
    return A100250_s[n - 1];
}
