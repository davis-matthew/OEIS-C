/*
 * A080521  Triangle read by rows; n-th row contains the lexicographically
 *          first set of n distinct positive integers whose sum is 2^n.
 * https://oeis.org/A080521
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   row r: 1, 2, ..., r-1, 2^r - r(r-1)/2
 * Range:     u8 n <= 44, u16 n <= 152, u32 n <= 560, u64 n <= 2144,
 *            u128 n <= 8384, big any n
 * Validated: full, pass, 10011 terms through n = 10011 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    uint64_t N = (uint64_t)n, r = 1;
    while (r * (r + 1) / 2 < N) r++;
    uint64_t k = N - r * (r - 1) / 2;
    if (k < r) return (seq_t)k;
    seq_t p = 1;
    for (uint64_t i = 0; i < r; i++) p *= (seq_t)2;   /* exact mod 2^w */
    return p - (seq_t)(r * (r - 1) / 2);
}
