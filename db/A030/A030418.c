/*
 * A030418  Least k such that the base 4 representation of n begins at s(k),
 *          where s=A030413.
 * https://oeis.org/A030418
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = least k such that the base-4 digits of n occur in the
 *            digit stream s = A030413 (concatenated base-4 Fibonacci numbers
 *            F_2, F_3, ...) starting at position k. Computed by search, with
 *            Fibonacci numbers kept as base-4 digit arrays
 * Range:     u8 n <= 45, u16 n <= 62, u32 n <= 62, u64 n <= 62, u128 n <= 62,
 *            big any n
 * Validated: partial, pass, 62 terms through n = 62 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    uint8_t pat[80];
    size_t L = 0;
    {
        uint8_t tmp[80];
        idx_t m = n;
        while (m != 0) { tmp[L++] = (uint8_t)(m % 4); m /= 4; }
        if (L == 0) { tmp[0] = 0; L = 1; }
        for (size_t i = 0; i < L; i++) pat[i] = tmp[L - 1 - i];
    }

    size_t bcap = 1024, blen = 0, start = 0;
    uint8_t *buf = (uint8_t *)malloc(bcap);

    size_t cap = 64;
    uint8_t *fa = (uint8_t *)malloc(cap);
    uint8_t *fb = (uint8_t *)malloc(cap);
    uint8_t *fc = (uint8_t *)malloc(cap);
    size_t la = 1, lb = 1, lc;
    fa[0] = 1;   /* F2 = 1 */
    fb[0] = 2;   /* F3 = 2 */

    for (;;) {
        /* append fa (LSB first) MSB-first to stream */
        if (blen + la + 1 > bcap) {
            while (blen + la + 1 > bcap) bcap *= 2;
            buf = (uint8_t *)realloc(buf, bcap);
        }
        for (size_t i = la; i > 0; i--) buf[blen++] = fa[i - 1];

        while (blen - start >= L) {
            if (memcmp(buf + start, pat, L) == 0) {
                size_t pos = start + 1;
                free(buf); free(fa); free(fb); free(fc);
                return (seq_t)pos;
            }
            start++;
        }

        /* advance: fc = fa + fb */
        if (lb + 2 > cap) {
            cap = (lb + 2) * 2;
            fa = (uint8_t *)realloc(fa, cap);
            fb = (uint8_t *)realloc(fb, cap);
            fc = (uint8_t *)realloc(fc, cap);
        }
        {
            unsigned carry = 0;
            lc = 0;
            for (size_t i = 0; i < lb; i++) {
                unsigned s = (unsigned)fb[i] + (i < la ? (unsigned)fa[i] : 0u) + carry;
                fc[lc++] = (uint8_t)(s & 3u);
                carry = s >> 2;
            }
            if (carry) fc[lc++] = (uint8_t)carry;
        }
        {
            uint8_t *t = fa;
            fa = fb; la = lb;
            fb = fc; lb = lc;
            fc = t;
        }
    }
}
