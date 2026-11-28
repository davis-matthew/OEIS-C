/*
 * A076737  Let u(1)=u(2)=u(3)=2, u(n)=(1+u(n-1)u(n-2))/u(n-3); then a(n) is
 *          the numerator of u(n).
 * https://oeis.org/A076737
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, frac, easy
 * Formula:   a(1..3) = 2; a(n) = 2^(n-2) + 1, divided by 3 when n is odd
 * Range:     u8 n <= 9, u16 n <= 17, u32 n <= 33, u64 n <= 65, u128 n <= 129,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-25)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

/* The division by 3 is exact; in fixed widths it is a multiplication by the
   inverse of 3 mod 2^128 (0xAAAA...AB), which is exact mod 2^w. */
seq_t a(idx_t n)
{
    if (n <= 3) return 2;
    seq_t p = 1;
    for (idx_t i = 0; i < n - 2; i++) p *= (seq_t)2;
    seq_t r = p + (seq_t)1;
    if (n & 1) {
#ifdef __cplusplus
        r = r / (seq_t)3;
#else
        unsigned __int128 inv3 = ((unsigned __int128)0xAAAAAAAAAAAAAAAAull << 64) | 0xAAAAAAAAAAAAAAABull;
        r = (seq_t)((unsigned __int128)r * inv3);
#endif
    }
    return r;
}
