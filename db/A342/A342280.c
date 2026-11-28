/*
 * A342280  a(n) = A001952(2*n+1).
 * https://oeis.org/A342280
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001952(2*n+1) = 2*m + floor(sqrt(2*m^2)) with m = 2*n+1
 * Range:     u8 n <= 36, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   isqrt_u128_to_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128_to_u64.h"

seq_t a(idx_t n)
{
    unsigned __int128 m = 2 * (unsigned __int128)n + 1;
    uint64_t r = isqrt_u128_to_u64(2 * m * m);
    seq_t v = (seq_t)n;
    v += (seq_t)n;
    v += (seq_t)n;
    v += (seq_t)n;
    v += (seq_t)2;
    v += (seq_t)r;
    return v;
}
