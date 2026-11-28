/*
 * A049776  Triangular array T read by rows: n-th row consists of fixed
 *          points, k, of n-th row of array t given by A049773; i.e., t(n,
 *          t(n,k)) = t(n,k).
 * https://oeis.org/A049776
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   row n (m=n-1) lists k+1 for each m-bit palindrome k (leading
 *            zeros allowed), in increasing order; this is the fixed-point set
 *            of the bit-reversal permutation A049773
 * Range:     u8 n <= 60, u16 n <= 61, u32 n <= 61, u64 n <= 61, u128 n <= 61,
 *            big any n
 * Validated: partial, pass, 61 terms through n = 61 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t rem = n;
    int m = 0;
    idx_t size = 1;
    while (rem > size) {
        rem -= size;
        m++;
        size = ((idx_t)1) << ((m + 1) / 2);
    }
    idx_t j = rem - 1;
    int h = (m + 1) / 2;
    int L = m / 2;
    seq_t p = ((seq_t)j) << (m - h);
    idx_t t = j >> (m & 1);
    seq_t rev = 0;
    for (int i = 0; i < L; ++i) {
        rev = (rev << 1) | (seq_t)(t & 1);
        t >>= 1;
    }
    p = p | rev;
    return p + 1;
}
