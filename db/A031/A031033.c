/*
 * A031033  Position of n-th 5 in A031027.
 * https://oeis.org/A031033
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 5 in the base-7 concatenation
 *            of Fibonacci numbers F(2), F(3), ... (A031027); computed by
 *            scanning with exact base-7 digit-array Fibonacci addition
 * Range:     u8 n <= 30, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    size_t cap = 64;
    unsigned char *p = (unsigned char *)calloc(cap, 1);
    unsigned char *c = (unsigned char *)calloc(cap, 1);
    size_t lp = 1, lc = 1;
    p[0] = 1; /* F1 */
    c[0] = 1; /* F2 */
    uint64_t cum = 0;
    uint64_t cnt = 0;

    for (;;) {
        for (size_t i = lc; i-- > 0;) {
            cum++;
            if (c[i] == 5) {
                cnt++;
                if (cnt == (uint64_t)n) {
                    free(p);
                    free(c);
                    return (seq_t)cum;
                }
            }
        }
        if (lc + 2 > cap) {
            size_t ncap = cap * 2;
            unsigned char *np = (unsigned char *)calloc(ncap, 1);
            unsigned char *nc = (unsigned char *)calloc(ncap, 1);
            for (size_t i = 0; i < lp; i++) np[i] = p[i];
            for (size_t i = 0; i < lc; i++) nc[i] = c[i];
            free(p);
            free(c);
            p = np;
            c = nc;
            cap = ncap;
        }
        /* p = p + c (lc >= lp) */
        unsigned carry = 0;
        for (size_t i = 0; i < lc; i++) {
            unsigned s = (unsigned)c[i] + (i < lp ? (unsigned)p[i] : 0u) + carry;
            if (s >= 7) {
                s -= 7;
                carry = 1;
            } else {
                carry = 0;
            }
            p[i] = (unsigned char)s;
        }
        size_t nl = lc;
        if (carry) {
            p[lc] = 1;
            nl = lc + 1;
        }
        /* new prev = c (len lc), new cur = p (len nl) */
        unsigned char *t = p;
        p = c;
        c = t;
        lp = lc;
        lc = nl;
    }
}
