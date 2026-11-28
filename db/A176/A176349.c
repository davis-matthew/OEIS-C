/*
 * A176349  Integers equal to sqrt(A169652(n)/900).
 * https://oeis.org/A176349
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(1) = 1, a(n+1) = a(n) + 30*a(n)^2 (equivalently a(n) = S/30
 *            where S(1)=30, S(k+1)=S(k)+S(k)^2)
 * Range:     u8 n <= 2, u16 n <= 3, u32 n <= 3, u64 n <= 4, u128 n <= 5,
 *            big any n
 * Validated: partial, pass, 7 terms through n = 7 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t b = 1;
    for (idx_t i = 1; i < n; ++i) {
        b = b + (seq_t)30 * b * b;
    }
    return b;
}
