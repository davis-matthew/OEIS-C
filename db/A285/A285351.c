/*
 * A285351  a(n) = 2n + 1 - A285346(n).
 * https://oeis.org/A285351
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = 2n + 1 - A285346(n), where A285346(n) is the position of
 *            the n-th 0 in the fixed point of 0 -> 10, 1 -> 1100 (built by
 *            self-expansion and scanned)
 * Range:     u8 n <= 10000, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>

static seq_t A285346_a(idx_t n)
{
    if (n < 1) return 0;
    size_t L = (size_t)n * 2 + 16;
    uint8_t *w = (uint8_t *)malloc(L);
    if (!w) return 0;
    size_t len = 0, i = 1;
    w[len++] = 1; w[len++] = 1; w[len++] = 0; w[len++] = 0;
    while (len < L && i < len) {
        if (w[i] == 0) {
            w[len++] = 1;
            if (len < L) w[len++] = 0;
        } else {
            w[len++] = 1;
            if (len < L) w[len++] = 1;
            if (len < L) w[len++] = 0;
            if (len < L) w[len++] = 0;
        }
        i++;
    }
    idx_t cnt = 0;
    size_t pos = 0;
    for (size_t k = 0; k < len; k++) {
        if (w[k] == 0) {
            cnt++;
            if (cnt == n) { pos = k + 1; break; }
        }
    }
    free(w);
    return (seq_t)pos;
}

seq_t a(idx_t n)
{
    if (n < 1) return 0;
    seq_t t = (seq_t)n * 2 + 1;
    seq_t p = A285346_a(n);
    return t - p;
}
