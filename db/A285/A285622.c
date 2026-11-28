/*
 * A285622  Positions of 0 in A285621; complement of A285623.
 * https://oeis.org/A285622
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = position of the n-th 0 in A285621, the fixed point of
 *            0->11, 1->1001 starting from 1; computed by generating the word
 * Range:     u8 n <= 98, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t target = (size_t)n * 4 + 64;
    unsigned char *w = (unsigned char *)malloc(target + 8);
    if (!w) return (seq_t)0;
    size_t len = 4;
    w[0] = 1; w[1] = 0; w[2] = 0; w[3] = 1;
    size_t i = 1;
    while (len < target) {
        if (w[i]) {
            w[len++] = 1; w[len++] = 0; w[len++] = 0; w[len++] = 1;
        } else {
            w[len++] = 1; w[len++] = 1;
        }
        i++;
    }
    idx_t cnt = 0;
    seq_t res = (seq_t)0;
    for (size_t k = 0; k < len; k++) {
        if (w[k] == 0) {
            cnt++;
            if (cnt == n) { res = (seq_t)(k + 1); break; }
        }
    }
    free(w);
    return res;
}
