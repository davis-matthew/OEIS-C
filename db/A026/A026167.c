/*
 * A026167  a(n) is the position of n in A026166.
 * https://oeis.org/A026167
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n in A026166, found by simulating A026166's
 *            rule: for m >= 2, h = floor((m-1)/2), put m at L = m-h if free,
 *            otherwise at R = m+h; a(1) = 1
 * Range:     u8 n <= 170, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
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
    if (n <= 1) return (seq_t)1;
    size_t cap = (size_t)n * 2 + 4;
    uint8_t *filled = (uint8_t *)calloc(cap, 1);
    if (!filled) abort();
    filled[1] = 1;
    idx_t pos = 1;
    for (idx_t m = 2; m <= n; ++m) {
        idx_t h = (m - 1) / 2;
        idx_t L = m - h;
        idx_t R = m + h;
        if (!filled[L]) { filled[L] = 1; pos = L; }
        else            { filled[R] = 1; pos = R; }
    }
    free(filled);
    return (seq_t)pos;
}
