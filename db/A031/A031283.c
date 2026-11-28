/*
 * A031283  a(n)=(# 2's)-(# 3's) in first n terms of A031269.
 * https://oeis.org/A031283
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = (# of digit 2) - (# of digit 3) among the first n digits
 *            of A031269 (base-5 expansions of F(2), F(3), ... concatenated);
 *            computed by streaming base-5 Fibonacci digits
 * Range:     i8 n <= 79, i16 n <= 79, i32 n <= 79, i64 n <= 79, i128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include <string.h>

seq_t a(idx_t n) {
    if (n == 0) return 0;
    size_t cap = (size_t)n + 16;
    unsigned char *prev = (unsigned char *)malloc(cap);
    unsigned char *cur  = (unsigned char *)malloc(cap);
    unsigned char *nxt  = (unsigned char *)malloc(cap);
    size_t lp = 1, lc = 1;
    prev[0] = 1; /* F1 */
    cur[0] = 1;  /* F2 */
    idx_t pos = 0;
    long long diff = 0;
    for (;;) {
        for (size_t i = lc; i > 0; i--) {
            unsigned d = cur[i - 1];
            if (d == 2) diff++;
            else if (d == 3) diff--;
            pos++;
            if (pos == n) {
                free(prev); free(cur); free(nxt);
                return (seq_t)diff;
            }
        }
        /* nxt = prev + cur, little-endian base 5 */
        size_t ln = lc > lp ? lc : lp;
        unsigned carry = 0;
        for (size_t i = 0; i < ln; i++) {
            unsigned s = carry + (i < lc ? cur[i] : 0) + (i < lp ? prev[i] : 0);
            if (s >= 5) { s -= 5; carry = 1; } else carry = 0;
            nxt[i] = (unsigned char)s;
        }
        if (carry) nxt[ln++] = 1;
        unsigned char *t = prev;
        prev = cur; lp = lc;
        cur = nxt; lc = ln;
        nxt = t;
    }
}
