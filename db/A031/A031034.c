/*
 * A031034  Position of n-th 6 in A031027.
 * https://oeis.org/A031034
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th digit 6 in the base-7 concatenation
 *            of Fibonacci numbers F(2), F(3), ... (A031027); computed by
 *            direct scan with base-7 digit-array big addition
 * Range:     u8 n <= 36, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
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
    unsigned char *prev = (unsigned char *)malloc(cap);
    unsigned char *curr = (unsigned char *)malloc(cap);
    size_t lp = 1, lc = 1;
    prev[0] = 1; /* F1, little-endian base 7 */
    curr[0] = 1; /* F2 */
    idx_t cum = 0;
    idx_t count = 0;

    for (;;) {
        for (size_t i = lc; i > 0; --i) {
            cum++;
            if (curr[i - 1] == 6) {
                count++;
                if (count == n) {
                    free(prev);
                    free(curr);
                    return (seq_t)cum;
                }
            }
        }
        /* next = prev + curr, stored into prev */
        if (lc + 2 > cap) {
            cap = (lc + 2) * 2;
            prev = (unsigned char *)realloc(prev, cap);
            curr = (unsigned char *)realloc(curr, cap);
        }
        unsigned carry = 0;
        for (size_t i = 0; i < lc; ++i) {
            unsigned s = (unsigned)curr[i] + (i < lp ? (unsigned)prev[i] : 0u) + carry;
            if (s >= 7) { s -= 7; carry = 1; } else carry = 0;
            prev[i] = (unsigned char)s;
        }
        size_t ln = lc;
        if (carry) { prev[ln++] = 1; }
        unsigned char *t = prev; prev = curr; curr = t;
        lp = lc;
        lc = ln;
    }
}
