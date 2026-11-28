/*
 * A030621  (# 4's)-(# 5's) in first n terms of A030604.
 * https://oeis.org/A030621
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  sign, base
 * Formula:   a(n) = (#4's) - (#5's) among the first n base-6 digits of the
 *            concatenation F(2),F(3),F(4),... = 1,2,3,5,12,21,33,54,...
 *            written in base 6 (A030604 read from its 1,2,3,5 start; terms
 *            checked against the listed values)
 * Range:     i8 n <= 5000, i16 n <= 5000, i32 n <= 5000, i64 n <= 5000,
 *            i128 n <= 5000, big any n
 * Validated: full, pass, 5000 terms through n = 5000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t cap = N + 4;
    unsigned char *x = (unsigned char *)calloc(cap, 1);
    unsigned char *y = (unsigned char *)calloc(cap, 1);
    unsigned char *z = (unsigned char *)calloc(cap, 1);
    if (!x || !y || !z) { free(x); free(y); free(z); return 0; }
    size_t lx = 1, ly = 1;
    x[0] = 1; /* F(2)=1 */
    y[0] = 2; /* F(3)=2 */
    size_t count = 0;
    long long c4 = 0, c5 = 0;

    while (count < N) {
        for (size_t i = lx; i > 0 && count < N; --i) {
            unsigned char d = x[i - 1];
            if (d == 4) c4++;
            else if (d == 5) c5++;
            count++;
        }
        if (count >= N) break;
        /* z = x + y in base 6 */
        size_t lz = (lx > ly) ? lx : ly;
        unsigned carry = 0;
        for (size_t i = 0; i < lz; ++i) {
            unsigned s = carry + (i < lx ? x[i] : 0) + (i < ly ? y[i] : 0);
            if (s >= 6) { z[i] = (unsigned char)(s - 6); carry = 1; }
            else { z[i] = (unsigned char)s; carry = 0; }
        }
        if (carry) z[lz++] = 1;
        unsigned char *t = x;
        x = y; lx = ly;
        y = z; ly = lz;
        z = t;
    }
    free(x); free(y); free(z);
    return (seq_t)(c4 - c5);
}
