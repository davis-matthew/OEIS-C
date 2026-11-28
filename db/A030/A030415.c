/*
 * A030415  Position of n-th 1 in A030413.
 * https://oeis.org/A030415
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in the concatenated base-4
 *            expansions of F(2), F(3), F(4), ... (A030413); computed by
 *            scanning, with Fibonacci numbers kept as base-4 digit arrays
 * Range:     u8 n <= 56, u16 n <= 56, u32 n <= 56, u64 n <= 56, u128 n <= 56,
 *            big any n
 * Validated: partial, pass, 56 terms through n = 56 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stddef.h>

#define A030415_MAXD 4096

seq_t a(idx_t n)
{
    static uint8_t bx[A030415_MAXD], by[A030415_MAXD], bz[A030415_MAXD];
    uint8_t *x = bx, *y = by, *z = bz, *t;
    size_t lx = 1, ly = 1;
    idx_t pos = 0, cnt = 0;

    x[0] = 1;   /* F2 = 1 */
    y[0] = 2;   /* F3 = 2 */

    for (;;) {
        for (size_t i = lx; i-- > 0; ) {
            ++pos;
            if (x[i] == 1) {
                ++cnt;
                if (cnt == n)
                    return (seq_t)pos;
            }
        }
        /* z = x + y */
        size_t m = lx > ly ? lx : ly;
        unsigned carry = 0;
        size_t i;
        for (i = 0; i < m; ++i) {
            unsigned s = carry + (i < lx ? x[i] : 0u) + (i < ly ? y[i] : 0u);
            z[i] = (uint8_t)(s & 3u);
            carry = s >> 2;
        }
        size_t lz = m;
        if (carry) z[lz++] = (uint8_t)carry;
        /* rotate: x <- y, y <- z, z <- old x */
        t = x; x = y; y = z; z = t;
        lx = ly; ly = lz;
    }
}
