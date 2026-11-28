/*
 * A173921  Sums of rows of the triangle in A173920.
 * https://oeis.org/A173921
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..L-1} [bit i of n] * #{0<=k<=n : bit (L-1-i) of
 *            k is 1}, L = max(1, bitlength(n)); i.e. row sum of A173920
 * Range:     u8 n <= 94, u16 n <= 320, u32 n <= 320, u64 n <= 320,
 *            u128 n <= 320, big any n
 * Validated: full, pass, 321 terms through n = 320 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    unsigned L = 1;
    while (L < 64 && (n >> L) != 0) L++;
    unsigned __int128 m = (unsigned __int128)n + 1;
    seq_t sum = 0;
    for (unsigned i = 0; i < L; i++) {
        if ((n >> i) & 1) {
            unsigned j = L - 1 - i;
            unsigned __int128 p = (unsigned __int128)1 << j;
            unsigned __int128 full = m / (p * 2) * p;
            unsigned __int128 rem = m % (p * 2);
            if (rem > p) full += rem - p;
            sum += (seq_t)full;
        }
    }
    return sum;
}
