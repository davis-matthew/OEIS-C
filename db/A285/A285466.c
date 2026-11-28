/*
 * A285466  Positions of 1 in A285464; complement of A285465.
 * https://oeis.org/A285466
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 1 in A285464, the fixed point of
 *            0->00010001, 1->1111110001 (square of 0->11, 1->0001); computed
 *            by generating the word
 * Range:     u8 n <= 114, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

seq_t a(idx_t n)
{
    static uint8_t *w = NULL;
    static size_t len = 0;
    static size_t ones = 0;

    if (n == 0) return (seq_t)0;
    size_t need = (size_t)n;

    if (w == NULL) {
        w = (uint8_t *)malloc(1);
        w[0] = 0;
        len = 1;
        ones = 0;
    }

    static const uint8_t t0[8]  = {0,0,0,1,0,0,0,1};
    static const uint8_t t1[10] = {1,1,1,1,1,1,0,0,0,1};

    while (ones < need) {
        size_t no = 0, nl = 0;
        for (size_t i = 0; i < len; ++i) {
            if (w[i] == 0) { no += 2; nl += 8; }
            else           { no += 7; nl += 10; }
        }
        uint8_t *nw = (uint8_t *)malloc(nl);
        size_t p = 0;
        for (size_t i = 0; i < len; ++i) {
            if (w[i] == 0) {
                for (int k = 0; k < 8; ++k) nw[p++] = t0[k];
            } else {
                for (int k = 0; k < 10; ++k) nw[p++] = t1[k];
            }
        }
        free(w);
        w = nw;
        len = nl;
        ones = no;
    }

    size_t cnt = 0;
    for (size_t i = 0; i < len; ++i) {
        if (w[i] == 1) {
            if (++cnt == need) return (seq_t)(i + 1);
        }
    }
    return (seq_t)0;
}
