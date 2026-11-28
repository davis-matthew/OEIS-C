/*
 * A275875  Subadditive triangle read by rows associated with the Grundy
 *          function A025480.
 * https://oeis.org/A275875
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl, more
 * Formula:   row r (r>=1) of the triangle, k=1..r: T(r,k) = number of terms
 *            equal to v = r+1-k among the first 2r terms of the fractal
 *            sequence A025480(n-1)+1 (1-indexed), i.e. number of j>=0 with
 *            (2v-1)*2^j <= 2r. Triangle is read by rows, a(0) = T(1,1)
 * Range:     u8 n <= 54, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <math.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n;
    uint64_t r = (uint64_t)((sqrt(8.0 * (double)N + 1.0) + 1.0) / 2.0);
    if (r < 1) r = 1;
    while (r * (r - 1) / 2 > N) r--;
    while (r * (r + 1) / 2 <= N) r++;
    uint64_t k = N - r * (r - 1) / 2 + 1;
    uint64_t v = r + 1 - k;
    uint64_t odd = 2 * v - 1;
    uint64_t m = 2 * r;
    unsigned c = 0;
    while (odd <= m) {
        c++;
        odd <<= 1;
    }
    return (seq_t)c;
}
