/*
 * A353149  Sum of the odd-indexed terms in the n-th row of the triangle
 *          A196020.
 * https://oeis.org/A353149
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k odd, k(k+1)/2 <= n, k | (n - k(k+1)/2)} (2*((n -
 *            k(k+1)/2)/k) + 1)
 * Range:     u8 n <= 89, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t sum = 0;
    idx_t k;
    for (k = 1; k * (k + 1) / 2 <= n; k += 2) {
        idx_t diff = n - k * (k + 1) / 2;
        if (diff % k == 0) {
            sum += (seq_t)2 * (seq_t)(diff / k) + 1;
        }
    }
    return sum;
}
