/*
 * A078159  a(n) = A055086(2^n).
 * https://oeis.org/A078159
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A055086(2^n) = floor(sqrt(2^(n+2)+1)) - 1; a(2n-2) = 2^n
 *            - 1
 * Range:     u8 n <= 14, u16 n <= 30, u32 n <= 44, u64 n <= 44, u128 n <= 44,
 *            big any n
 * Validated: partial, pass, 44 terms through n = 44 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)2;
    if ((n & 1) == 0) {
        /* 2^(n+2) is a perfect square 4^(n/2+1); the +1 does not change the floor */
        seq_t p = (seq_t)1;
        p <<= (unsigned)(n / 2 + 1);
        return p - 1;
    }
    /* n odd: floor(sqrt(2*4^k)) with k = (n+1)/2, built bit by bit while
       tracking the residual e = 2*4^j - s^2, so nothing overflows */
    idx_t k = (n + 1) / 2;
    seq_t s = 1, e = 1;
    for (idx_t j = 0; j < k; j++) {
        if (e >= s + 1) {
            seq_t ne = (e - s) * 4 - 1;
            s = s * 2 + 1;
            e = ne;
        } else {
            s = s * 2;
            e = e * 4;
        }
    }
    return s - 1;
}
