/*
 * A285032  Positions of 0 in A285031; complement of A285033.
 * https://oeis.org/A285032
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285031, the 0-limiting word of
 *            0->10, 1->001 (found by iterating the morphism)
 * Range:     u8 n <= 149, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static uint8_t *A285032_step(const uint8_t *w, size_t len, size_t *outlen)
{
    uint8_t *nx = (uint8_t *)malloc(len * 3 + 1);
    if (!nx) return NULL;
    size_t m = 0;
    for (size_t i = 0; i < len; ++i) {
        if (w[i] == 0) { nx[m++] = 1; nx[m++] = 0; }
        else           { nx[m++] = 0; nx[m++] = 0; nx[m++] = 1; }
    }
    *outlen = m;
    return nx;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    size_t len = 1;
    uint8_t *w = (uint8_t *)malloc(1);
    if (!w) return 0;
    w[0] = 0;
    for (;;) {
        size_t zeros = 0;
        for (size_t i = 0; i < len; ++i)
            if (w[i] == 0) ++zeros;
        if ((idx_t)zeros >= n) break;
        /* two iterations keep the word 0-limiting (even step) */
        size_t l1 = 0, l2 = 0;
        uint8_t *w1 = A285032_step(w, len, &l1);
        if (!w1) { free(w); return 0; }
        free(w);
        uint8_t *w2 = A285032_step(w1, l1, &l2);
        free(w1);
        if (!w2) return 0;
        w = w2;
        len = l2;
    }
    idx_t cnt = 0;
    size_t pos = 0;
    for (size_t i = 0; i < len; ++i) {
        if (w[i] == 0) {
            ++cnt;
            if (cnt == n) { pos = i + 1; break; }
        }
    }
    free(w);
    return (seq_t)pos;
}
