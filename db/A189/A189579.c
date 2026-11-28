/*
 * A189579  Partial sums of A189576.
 * https://oeis.org/A189579
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=1..n} A189576(k), where A189576 is the fixed point
 *            of the morphism 0->01, 1->110 (generated incrementally, starting
 *            0,1,...)
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint8_t *A189579_w = NULL;
static size_t A189579_len = 0, A189579_cap = 0, A189579_rd = 0;

static int A189579_push(uint8_t v)
{
    if (A189579_len == A189579_cap) {
        size_t nc = A189579_cap ? A189579_cap * 2 : 1024;
        uint8_t *p = (uint8_t *)realloc(A189579_w, nc);
        if (p == NULL)
            return 0;
        A189579_w = p;
        A189579_cap = nc;
    }
    A189579_w[A189579_len++] = v;
    return 1;
}

seq_t a(idx_t n)
{
    seq_t s = 0;
    size_t target = (size_t)n;
    if (A189579_len == 0) {
        /* image of the first symbol 0 is "01"; the next symbol to expand is w[1] */
        if (!A189579_push(0) || !A189579_push(1)) return 0;
        A189579_rd = 1;
    }
    while (A189579_len < target) {
        uint8_t c = A189579_w[A189579_rd++];
        if (c == 0) {
            if (!A189579_push(0) || !A189579_push(1)) return 0;
        } else {
            if (!A189579_push(1) || !A189579_push(1) || !A189579_push(0)) return 0;
        }
    }
    for (size_t i = 0; i < target; ++i)
        s += (seq_t)A189579_w[i];
    return s;
}
