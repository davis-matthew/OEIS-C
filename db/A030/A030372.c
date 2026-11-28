/*
 * A030372  (# 1's)-(# 2's) in first n terms of A030363.
 * https://oeis.org/A030372
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (number of 1's) - (number of 2's) among the first n terms
 *            of A030363, the concatenation of base-3 representations of F(2),
 *            F(3), F(4), ... (F(1)=F(2)=1). Computed by direct simulation
 *            with base-3 digit-array Fibonacci addition
 * Range:     i8 n <= 90, i16 n <= 90, i32 n <= 90, i64 n <= 90, i128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    size_t cap = (size_t)n + 8;
    uint8_t *x = (uint8_t *)malloc(cap);
    uint8_t *y = (uint8_t *)malloc(cap);
    memset(x, 0, cap);
    memset(y, 0, cap);
    /* x = prev (F1), y = curr (F2), digits LSB first */
    x[0] = 1; size_t lx = 1;
    y[0] = 1; size_t ly = 1;
    idx_t remaining = n;
    long long total = 0;

    while (remaining > 0) {
        size_t take = ly;
        if ((idx_t)take > remaining) take = (size_t)remaining;
        /* take the most significant 'take' digits */
        for (size_t i = 0; i < take; i++) {
            uint8_t d = y[ly - 1 - i];
            if (d == 1) total++;
            else if (d == 2) total--;
        }
        remaining -= (idx_t)take;
        if (remaining == 0) break;

        /* x = x + y (base 3), then swap so y is the new current */
        size_t m = (lx > ly) ? lx : ly;
        unsigned carry = 0;
        for (size_t i = 0; i < m; i++) {
            unsigned s = carry + (i < lx ? x[i] : 0) + (i < ly ? y[i] : 0);
            if (s >= 3) { s -= 3; carry = 1; } else carry = 0;
            x[i] = (uint8_t)s;
        }
        size_t nl = m;
        if (carry) { x[m] = 1; nl = m + 1; }
        uint8_t *t = x; x = y; y = t;
        lx = ly;
        ly = nl;
    }

    free(x);
    free(y);
    return (seq_t)total;
}
