/*
 * A031271  Position of n-th 1 in A031269.
 * https://oeis.org/A031271
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 1 in the concatenation of the
 *            base-5 representations of F(2), F(3), F(4), ... (A031269);
 *            computed by direct scan using base-5 digit arrays for the
 *            Fibonacci numbers
 * Range:     u8 n <= 52, u16 n <= 52, u32 n <= 52, u64 n <= 52, u128 n <= 52,
 *            big any n
 * Validated: partial, pass, 52 terms through n = 52 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t cap = 256;
    unsigned char *p = (unsigned char *)calloc(cap, 1);  /* F(k-1), little-endian base 5 */
    unsigned char *c = (unsigned char *)calloc(cap, 1);  /* F(k) */
    size_t lp = 1, lc = 1;
    p[0] = 1;
    c[0] = 1;
    idx_t pos = 0, cnt = 0;
    for (;;) {
        for (size_t i = lc; i-- > 0;) {
            pos++;
            if (c[i] == 1) {
                cnt++;
                if (cnt == n) {
                    free(p);
                    free(c);
                    return (seq_t)pos;
                }
            }
        }
        /* p = p + c, then swap */
        if (lc + 2 > cap) {
            size_t ncap = cap * 2;
            unsigned char *np = (unsigned char *)calloc(ncap, 1);
            unsigned char *nc = (unsigned char *)calloc(ncap, 1);
            memcpy(np, p, cap);
            memcpy(nc, c, cap);
            free(p);
            free(c);
            p = np;
            c = nc;
            cap = ncap;
        }
        unsigned carry = 0;
        size_t i;
        for (i = 0; i < lc; i++) {
            unsigned s = (unsigned)c[i] + (i < lp ? (unsigned)p[i] : 0u) + carry;
            if (s >= 5) { s -= 5; carry = 1; } else carry = 0;
            p[i] = (unsigned char)s;
        }
        size_t nl = lc;
        if (carry) { p[i] = 1; nl = lc + 1; }
        unsigned char *t = p; p = c; c = t;
        lp = lc;
        lc = nl;
    }
}
