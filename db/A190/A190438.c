/*
 * A190438  Positions of 1 in A190436.
 * https://oeis.org/A190438
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 such that A190436(m) = 1, where A190436(m) =
 *            floor((3m+2)*phi) - 3*floor(m*phi) - 3, phi=(1+sqrt(5))/2; found
 *            by linear scan
 * Range:     u8 n <= 84, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_u128_to_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128_to_u64.h"

static uint64_t A190438_floor_phi(uint64_t k)
{
    unsigned __int128 v = (unsigned __int128)k * k * 5;
    uint64_t s = isqrt_u128_to_u64(v);
    return (s + k) / 2;
}

static int64_t A190438_A190436(uint64_t m)
{
    uint64_t t1 = A190438_floor_phi(3 * m + 2);
    uint64_t t2 = A190438_floor_phi(m);
    return (int64_t)t1 - 3 * (int64_t)t2 - 3;
}

seq_t a(idx_t n)
{
    uint64_t m = 0;
    uint64_t cnt = 0;
    while (cnt < (uint64_t)n) {
        m++;
        if (A190438_A190436(m) == 1) cnt++;
    }
    return (seq_t)m;
}
