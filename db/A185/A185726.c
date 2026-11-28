/*
 * A185726  Array associated with A049480, by descending antidiagonals.
 * https://oeis.org/A185726
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(n) = T(i,j), the array read by descending antidiagonals (i =
 *            row = position on antidiagonal, j = d+1-i), where T(i,j) =
 *            Sum_{r<=i, c<=j} D(r,c), with D(r,c) = (c-1)^2 + 2r - 1 if r <=
 *            c, else (r-1)^2 + 2c (D lists the naturals layer by layer)
 * Range:     u8 n <= 37, u16 n <= 96, u32 n <= 96, u64 n <= 96, u128 n <= 96,
 *            big any n
 * Validated: partial, pass, 96 terms through n = 96 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A185726_D(idx_t r, idx_t c)
{
    if (r <= c) {
        seq_t t = (seq_t)(c - 1);
        return t * t + (seq_t)2 * (seq_t)r - (seq_t)1;
    } else {
        seq_t t = (seq_t)(r - 1);
        return t * t + (seq_t)2 * (seq_t)c;
    }
}

seq_t a(idx_t n)
{
    idx_t d = 1;
    idx_t prev = 0;
    while (prev + d < n) {
        prev += d;
        d++;
    }
    idx_t p = n - prev;       /* 1..d */
    idx_t ri = p;
    idx_t cj = d + 1 - p;
    seq_t sum = 0;
    for (idx_t r = 1; r <= ri; r++) {
        for (idx_t c = 1; c <= cj; c++) {
            sum += A185726_D(r, c);
        }
    }
    return sum;
}
