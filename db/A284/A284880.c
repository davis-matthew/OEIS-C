/*
 * A284880  Positions of 1 in A284878; complement of A284879.
 * https://oeis.org/A284880
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A284878, the fixed point of
 *            0->01, 1->0110 (found by generating the word)
 * Range:     u8 n <= 127, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

static unsigned char *A284880_w = NULL;
static size_t A284880_len = 0;

static void A284880_expand(void)
{
    if (A284880_len == 0) {
        A284880_w = (unsigned char *)malloc(1);
        A284880_w[0] = 0;
        A284880_len = 1;
        return;
    }
    unsigned char *nw = (unsigned char *)malloc(A284880_len * 4 + 4);
    size_t pos = 0;
    for (size_t i = 0; i < A284880_len; ++i) {
        nw[pos++] = 0;
        nw[pos++] = 1;
        if (A284880_w[i]) {
            nw[pos++] = 1;
            nw[pos++] = 0;
        }
    }
    free(A284880_w);
    A284880_w = nw;
    A284880_len = pos;
}

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    for (;;) {
        idx_t cnt = 0;
        for (size_t i = 0; i < A284880_len; ++i) {
            if (A284880_w[i]) {
                ++cnt;
                if (cnt == n) return (seq_t)(i + 1);
            }
        }
        A284880_expand();
    }
}
