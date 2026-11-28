/*
 * A300838  Permutation of nonnegative integers: a(n) = A057300(A003188(n)).
 * https://oeis.org/A300838
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base, easy
 * Formula:   a(n) = A057300(A003188(n)), where A003188(n) = n XOR floor(n/2)
 *            and A057300 swaps adjacent bit pairs (base-4 digits 1<->2)
 * Range:     u8 n <= 255, u16 n <= 16383, u32 n <= 16383, u64 n <= 16383,
 *            u128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t g = (seq_t)n;
    g = g ^ (g >> 1);
    seq_t res = 0;
    seq_t place = 1;
    while (g > 0) {
        int k = (int)(g & 3);
        int m = (k == 1) ? 2 : (k == 2) ? 1 : k;
        res += (seq_t)m * place;
        g >>= 2;
        if (g > 0) place <<= 2;
    }
    return res;
}
