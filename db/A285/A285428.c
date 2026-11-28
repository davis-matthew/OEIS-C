/*
 * A285428  Positions of 0 in A285427; complement of A285429.
 * https://oeis.org/A285428
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285427, the fixed point of the
 *            morphism 0->11, 1->100 (word 100111110...); found by generating
 *            the word
 * Range:     u8 n <= 110, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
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
    size_t cap = (size_t)(n * 3 + 16);
    unsigned char *w = (unsigned char *)malloc(cap);
    if (!w) return (seq_t)0;
    size_t len = 0, i = 1;
    idx_t zeros = 0;

    /* The fixed point starts with the image of 1: 1,0,0 */
    w[len++] = 1;
    w[len++] = 0;
    zeros++;
    if (zeros == n) { free(w); return (seq_t)len; }
    w[len++] = 0;
    zeros++;
    if (zeros == n) { free(w); return (seq_t)len; }

    for (;;) {
        unsigned char c = w[i++];
        unsigned char img[3];
        int k;
        if (c == 0) { img[0] = 1; img[1] = 1; k = 2; }
        else { img[0] = 1; img[1] = 0; img[2] = 0; k = 3; }
        for (int j = 0; j < k; j++) {
            if (len == cap) {
                cap *= 2;
                unsigned char *t = (unsigned char *)realloc(w, cap);
                if (!t) { free(w); return (seq_t)0; }
                w = t;
            }
            w[len++] = img[j];
            if (img[j] == 0) {
                zeros++;
                if (zeros == n) {
                    free(w);
                    return (seq_t)len;
                }
            }
        }
    }
}
