/*
 * A029846  a(n) = a(n-1)*b(n-2)+2, b() given by A029758.
 * https://oeis.org/A029846
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  easy, nonn
 * Formula:   a(n) = a(n-1)*b(n-2) + 2, with a(0) = 1, a(1) = 3; b = A029758:
 *            b(0) = 1, b(1) = 1, b(n+1) = b(n)^2 + 2*b(n)*b(n-1)
 * Range:     u8 n <= 4, u16 n <= 5, u32 n <= 6, u64 n <= 7, u128 n <= 8,
 *            big any n
 * Validated: full, pass, 14 terms through n = 13 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    seq_t x = (seq_t)3;
    seq_t bm = (seq_t)1;  /* b(i-2) */
    seq_t bn = (seq_t)1;  /* b(i-1) */
    for (idx_t i = 2; i <= n; ++i) {
        x = x * bm + (seq_t)2;
        if (i < n) {
            seq_t nx = bn * bn + (seq_t)2 * bn * bm;
            bm = bn;
            bn = nx;
        }
    }
    return x;
}
