/*
 * A035487  Second column of Stolarsky array.
 * https://oeis.org/A035487
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A007067(A007064(n)), with A007064(n) =
 *            floor((6n-1+floor(sqrt(5*(2n-1)^2)))/4) and A007067(m) =
 *            floor((m+1+floor(sqrt(5*m^2)))/2)
 * Range:     u8 n <= 48, u16 n <= 48, u32 n <= 48, u64 n <= 48, u128 n <= 48,
 *            big any n
 * Validated: partial, pass, 48 terms through n = 48 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static seq_t A035487_u128_to_seq(unsigned __int128 u)
{
    seq_t r = 0;
    int k;
    for (k = 3; k >= 0; k--) {
        r = r * 65536ULL;
        r = r * 65536ULL;
        r += (seq_t)(uint64_t)(uint32_t)(u >> (32 * k));
    }
    return r;
}

seq_t a(idx_t n) {
    unsigned __int128 k = (unsigned __int128)2 * n - 1;
    unsigned __int128 s = isqrt_u128(k * k * 5);
    unsigned __int128 m = ((unsigned __int128)6 * n - 1 + s) / 4;
    unsigned __int128 t = isqrt_u128(5 * m * m);
    unsigned __int128 r = (m + 1 + t) / 2;
    return A035487_u128_to_seq(r);
}
