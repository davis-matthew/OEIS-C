/*
 * A160744  a(n) = A151566(n)*3.
 * https://oeis.org/A160744
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 3*A151566(n); A151566(2n) = 2*Sum_{k=0..n-1}
 *            2^popcount(k), A151566(2n+1) = A151566(2n) + 2^popcount(n)
 * Range:     u8 n <= 23, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 0) return 0;
    idx_t half = n >> 1;
    seq_t g = 0;
    for (idx_t k = 0; k < half; ++k) {
        g += (seq_t)1 << __builtin_popcountll((unsigned long long)k);
    }
    seq_t r = g * 2;
    if (n & 1) {
        r += (seq_t)1 << __builtin_popcountll((unsigned long long)half);
    }
    return r * 3;
}
