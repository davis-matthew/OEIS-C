/*
 * A189577  Positions of 0 in A189576; complement of A189578.
 * https://oeis.org/A189577
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in the fixed point of the morphism
 *            0->01, 1->110 (A189576), found by generating the word and
 *            scanning it
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 77 terms through n = 77 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t cap = 64;
    uint8_t *w = (uint8_t *)malloc(cap);
    if (!w) return 0;
    /* fixed point starts with the image of its first symbol 0: "01" */
    w[0] = 0; w[1] = 1;
    size_t len = 2, i = 1;   /* next symbol to expand is w[1] */
    idx_t count = 0;
    size_t j = 0;
    for (;;) {
        while (len <= j) {
            if (len + 3 > cap) {
                cap *= 2;
                uint8_t *t = (uint8_t *)realloc(w, cap);
                if (!t) { free(w); return 0; }
                w = t;
            }
            if (w[i] == 0) {
                w[len++] = 0; w[len++] = 1;
            } else {
                w[len++] = 1; w[len++] = 1; w[len++] = 0;
            }
            i++;
        }
        if (w[j] == 0) {
            count++;
            if (count == n) break;
        }
        j++;
    }
    free(w);
    return (seq_t)(j + 1);
}
