/*
 * A031072  Position of n-th 4 in A031067.
 * https://oeis.org/A031072
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 4 in the concatenation of
 *            base-8 representations of Fibonacci numbers F(2), F(3), ...
 *            (A031067); computed by scanning with an octal big-digit
 *            Fibonacci
 * Range:     u8 n <= 20, u16 n <= 47, u32 n <= 47, u64 n <= 47, u128 n <= 47,
 *            big any n
 * Validated: partial, pass, 47 terms through n = 47 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    size_t cap = 64;
    unsigned char *p = (unsigned char *)calloc(cap, 1);
    unsigned char *c = (unsigned char *)calloc(cap, 1);
    unsigned char *x = (unsigned char *)calloc(cap, 1);
    size_t pl = 1, cl = 1;
    p[0] = 1; /* F1 */
    c[0] = 1; /* F2 */
    idx_t count = 0;
    idx_t pos = 0;
    for (;;) {
        /* scan digits of c, most significant first */
        for (size_t i = cl; i-- > 0;) {
            pos++;
            if (c[i] == 4) {
                count++;
                if (count == n) {
                    free(p); free(c); free(x);
                    return (seq_t)pos;
                }
            }
        }
        /* next = p + c */
        if (cl + 2 > cap) {
            size_t nc = cap * 2;
            p = (unsigned char *)realloc(p, nc);
            c = (unsigned char *)realloc(c, nc);
            x = (unsigned char *)realloc(x, nc);
            memset(p + cap, 0, nc - cap);
            memset(c + cap, 0, nc - cap);
            memset(x + cap, 0, nc - cap);
            cap = nc;
        }
        unsigned carry = 0;
        size_t i;
        for (i = 0; i < cl; i++) {
            unsigned s = c[i] + (i < pl ? p[i] : 0) + carry;
            x[i] = (unsigned char)(s & 7);
            carry = s >> 3;
        }
        size_t nl = cl;
        if (carry) { x[nl++] = (unsigned char)carry; }
        /* rotate */
        unsigned char *t = p;
        p = c; pl = cl;
        c = x; cl = nl;
        x = t;
    }
}
