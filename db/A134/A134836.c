/*
 * A134836  Antidiagonals of the array: A007318 * A002260(transposed).
 * https://oeis.org/A134836
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   T(d,k) = M(d+1-k, k), k=1..d, antidiagonals of the array M(i,j)
 *            = Sum_{t=0..min(i,j)-1} C(i-1,t)*(t+1) (A007318 * transposed
 *            A002260)
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n) {
    idx_t d = 1;
    while (d * (d + 1) / 2 < n) d++;
    idx_t k = n - d * (d - 1) / 2;   /* 1..d */
    idx_t i = d + 1 - k;
    idx_t j = k;
    idx_t m = i < j ? i : j;
    seq_t c = 1;
    seq_t sum = 0;
    for (idx_t t = 0; t < m; t++) {
        sum += c * (seq_t)(t + 1);
        if (t + 1 < m) {
            c = c * (seq_t)(i - 1 - t) / (seq_t)(t + 1);
        }
    }
    return sum;
}
