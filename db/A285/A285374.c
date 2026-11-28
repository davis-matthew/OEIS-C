/*
 * A285374  Positions of 0 in A285373; complement of A285375.
 * https://oeis.org/A285374
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285373, the fixed point of the
 *            morphism 0 -> 10, 1 -> 1110; the fixed point is built by
 *            generating it in place from its own prefix
 * Range:     u8 n <= 74, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)0;
    size_t nn = (size_t)n;
    unsigned char *w = (unsigned char *)malloc(4 * nn + 16);
    size_t len, i, zeros = 0, pos = 0;
    /* fixed point begins with h(1) = 1110; then w = h(w) is generated
       by reading w[i] for i >= 1 and appending h(w[i]) */
    w[0] = 1; w[1] = 1; w[2] = 1; w[3] = 0;
    len = 4;
    /* each image contains exactly one 0, so after nn reads we have > nn zeros */
    for (i = 1; i <= nn && i < len; ++i) {
        if (w[i] == 1) {
            w[len++] = 1; w[len++] = 1; w[len++] = 1; w[len++] = 0;
        } else {
            w[len++] = 1; w[len++] = 0;
        }
    }
    for (i = 0; i < len; ++i) {
        if (w[i] == 0) {
            ++zeros;
            if (zeros == nn) { pos = i + 1; break; }
        }
    }
    free(w);
    return (seq_t)pos;
}
