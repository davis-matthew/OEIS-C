/*
 * A031028  Position of n-th 0 in A031027.
 * https://oeis.org/A031028
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A031027, the base-7 digits of
 *            Fibonacci(2), Fibonacci(3), ... concatenated; computed by
 *            scanning with exact base-7 digit-array Fibonacci addition
 * Range:     u8 n <= 25, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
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
    size_t cap = 64;
    unsigned char *prev = (unsigned char *)malloc(cap);
    unsigned char *cur = (unsigned char *)malloc(cap);
    unsigned char *nxt = (unsigned char *)malloc(cap);
    size_t lp = 1, lc = 1;      /* little-endian digit arrays */
    prev[0] = 1;                /* F1 */
    cur[0] = 1;                 /* F2 */
    idx_t pos = 0, zeros = 0;

    for (;;) {
        for (size_t i = lc; i-- > 0;) {
            pos++;
            if (cur[i] == 0) {
                zeros++;
                if (zeros == n) {
                    free(prev); free(cur); free(nxt);
                    return (seq_t)pos;
                }
            }
        }
        if (lc + 2 > cap) {
            cap = (lc + 2) * 2;
            prev = (unsigned char *)realloc(prev, cap);
            cur = (unsigned char *)realloc(cur, cap);
            nxt = (unsigned char *)realloc(nxt, cap);
        }
        size_t ln = lc;
        unsigned carry = 0;
        for (size_t i = 0; i < ln; i++) {
            unsigned s = (unsigned)cur[i] + (i < lp ? (unsigned)prev[i] : 0u) + carry;
            if (s >= 7) { s -= 7; carry = 1; } else carry = 0;
            nxt[i] = (unsigned char)s;
        }
        if (carry) nxt[ln++] = 1;
        unsigned char *t = prev;
        prev = cur; lp = lc;
        cur = nxt; lc = ln;
        nxt = t;
    }
}
