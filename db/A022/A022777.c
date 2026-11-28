/*
 * A022777  Place where n-th 1 occurs in A007337.
 * https://oeis.org/A022777
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + Sum_{k=1..n-1} floor(k*sqrt(3)); equivalently a(1) =
 *            1, a(n) = a(n-1) + floor((n-1)*sqrt(3)) + 1
 * Range:     u8 n <= 17, u16 n <= 49, u32 n <= 49, u64 n <= 49, u128 n <= 49,
 *            big any n
 * Validated: partial, pass, 49 terms through n = 49 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

seq_t a(idx_t n)
{
    seq_t s = (seq_t)n;
    for (idx_t k = 1; k < n; k++) {
        unsigned __int128 t = (unsigned __int128)k * k * 3;
        unsigned long long f = (unsigned long long)isqrt_u128(t);
        s += (seq_t)f;
    }
    return s;
}
