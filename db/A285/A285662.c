/*
 * A285662  Positions of 0 in A285661; complement of A285663.
 * https://oeis.org/A285662
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in the fixed point of 1->1100,
 *            0->11 (A285661), found by iterating the morphism from "1"
 * Range:     u8 n <= 96, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    static uint8_t *word = NULL;
    static size_t len = 0;
    static size_t zeros = 0;
    size_t nn = (size_t)n;

    if (n == 0) return (seq_t)0;

    if (word == NULL) {
        word = (uint8_t *)malloc(1);
        word[0] = 1;
        len = 1;
        zeros = 0;
    }

    while (zeros < nn) {
        uint8_t *nw = (uint8_t *)malloc(len * 4 + 16);
        size_t pos = 0, z = 0;
        for (size_t i = 0; i < len; ++i) {
            nw[pos++] = 1;
            nw[pos++] = 1;
            if (word[i]) {
                nw[pos++] = 0;
                nw[pos++] = 0;
                z += 2;
            }
        }
        free(word);
        word = nw;
        len = pos;
        zeros = z;
    }

    size_t cnt = 0;
    for (size_t i = 0; i < len; ++i) {
        if (!word[i]) {
            if (++cnt == nn)
                return (seq_t)(i + 1);
        }
    }
    return (seq_t)0;
}
