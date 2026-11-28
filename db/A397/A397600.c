/*
 * A397600  Number of increasing 3-term arithmetic progressions in an n^d
 *          hypercube, array A(n,d) read by antidiagonals.
 * https://oeis.org/A397600
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl, easy
 * Formula:   A(N,D) = ((x^2+y^2)^D - N^D)/2, x = floor(N/2), y = ceil(N/2); with S = x^2+y^2 this is
 *            ((S-N)/2) * Sum_{i<D} S^i N^(D-1-i), S-N = x(x-1)+y(y-1) even (exact mod 2^w)
 * Range:     u8 n <= 17, u16 n <= 39, u32 n <= 82, u64 n <= 196,
 *            u128 n <= 505, big any n
 * Validated: full, pass, 11325 terms through n = 11325 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t s = 2, cum = 1;
    while ((uint64_t)n > cum) { ++s; cum += s - 1; }
    uint64_t N = (uint64_t)n - (cum - (s - 1)), D = s - N;
    uint64_t x = N / 2, y = N - x;
    seq_t S = (seq_t)(x * x + y * y), NN = (seq_t)N, h = (seq_t)((x * (x - (x > 0)) + y * (y - 1)) / 2);
    if (x == 0) h = (seq_t)((y * (y - 1)) / 2);
    seq_t sum = 0, sp = 1;
    for (uint64_t i = 0; i < D; i++) {
        seq_t t = sp;
        for (uint64_t j = 0; j + 1 + i < D; j++) t *= NN;
        sum += t;
        sp *= S;
    }
    return h * sum;
}
