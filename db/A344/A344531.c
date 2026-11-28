/*
 * A344531  a(n) = Sum_{k >= 0} b_k * 2^A061579(k) for any number n with
 *          binary expansion Sum_{k >= 0} b_k * 2^k.
 * https://oeis.org/A344531
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = Sum_{k>=0} b_k * 2^A061579(k), where n = Sum b_k*2^k;
 *            A061579(k) = T(m-1)+T(m)-1-k for T(m-1) <= k < T(m),
 *            T(m)=m(m+1)/2
 * Range:     u8 n <= 63, u16 n <= 32767, u32 n <= 32767, u64 n <= 32767,
 *            u128 n <= 32767, big any n
 * Validated: full, pass, 32768 terms through n = 32767 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t result = 0;
    unsigned k;
    for (k = 0; k < 64; k++) {
        if ((n >> k) & 1) {
            /* find block m with T(m-1) <= k < T(m) */
            unsigned m = 1;
            unsigned lo = 0; /* T(m-1) */
            while (lo + m <= k) {
                lo += m;
                m++;
            }
            unsigned pos = 2 * lo + m - 1 - k;
            seq_t p = 1;
            unsigned i;
            for (i = 0; i < pos; i++) p = p * 2;
            result = result + p;
        }
    }
    return result;
}
