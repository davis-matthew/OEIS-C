/*
 * A031075  Position of n-th 7 in A031067.
 * https://oeis.org/A031075
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 7 in the concatenation of the
 *            base-8 representations of F(2), F(3), F(4), ... (A031067);
 *            computed by scanning, with Fibonacci numbers kept as base-8
 *            digit arrays
 * Range:     u8 n <= 27, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t cap = 64;
    unsigned char *p = (unsigned char *)malloc(cap);
    unsigned char *c = (unsigned char *)malloc(cap);
    unsigned char *t = (unsigned char *)malloc(cap);
    size_t plen = 1, clen = 1;
    p[0] = 1;   /* F1 */
    c[0] = 1;   /* F2 */
    idx_t pos = 0, cnt = 0;
    for (;;) {
        for (size_t i = clen; i-- > 0;) {
            pos++;
            if (c[i] == 7) {
                cnt++;
                if (cnt == n) {
                    free(p); free(c); free(t);
                    return (seq_t)pos;
                }
            }
        }
        if (clen + 2 > cap) {
            cap *= 2;
            p = (unsigned char *)realloc(p, cap);
            c = (unsigned char *)realloc(c, cap);
            t = (unsigned char *)realloc(t, cap);
        }
        unsigned carry = 0;
        for (size_t i = 0; i < clen; i++) {
            unsigned s = c[i] + (i < plen ? p[i] : 0u) + carry;
            t[i] = (unsigned char)(s & 7u);
            carry = s >> 3;
        }
        size_t len = clen;
        if (carry) t[len++] = (unsigned char)carry;
        unsigned char *old = p;
        p = c; plen = clen;
        c = t; clen = len;
        t = old;
    }
}
