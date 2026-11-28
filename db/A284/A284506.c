/*
 * A284506  Positions of 0 in A284505; complement of A284507.
 * https://oeis.org/A284506
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in the fixed point of 0->1,
 *            1->1100 (A284505); computed by generating the word and scanning
 *            for zeros
 * Range:     u8 n <= 108, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    static uint8_t *w = NULL;
    static idx_t len = 0;
    static idx_t *zeros = NULL;
    static idx_t nz = 0;

    if (n < 1) return (seq_t)0;

    if (len == 0) {
        w = (uint8_t *)malloc(1);
        if (!w) abort();
        w[0] = 1;
        len = 1;
    }

    while (nz < n) {
        uint8_t *nw = (uint8_t *)malloc((size_t)len * 4);
        if (!nw) abort();
        idx_t pos = 0;
        for (idx_t i = 0; i < len; ++i) {
            if (w[i] == 0) {
                nw[pos++] = 1;
            } else {
                nw[pos++] = 1;
                nw[pos++] = 1;
                nw[pos++] = 0;
                nw[pos++] = 0;
            }
        }
        free(w);
        w = nw;
        len = pos;

        free(zeros);
        zeros = (idx_t *)malloc(sizeof(idx_t) * (size_t)len);
        if (!zeros) abort();
        nz = 0;
        for (idx_t i = 0; i < len; ++i) {
            if (w[i] == 0) zeros[nz++] = i + 1;
        }
    }

    return (seq_t)zeros[n - 1];
}
