/*
 * A190439  Positions of 2 in A190436.
 * https://oeis.org/A190439
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190436(m) = 2, where A190436(m) =
 *            floor((3m+2)*phi) - 3*floor(m*phi) - 3; found by scanning m
 *            upward
 * Range:     u8 n <= 86, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_u128_to_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128_to_u64.h"

static uint64_t A190439_floor_phi(uint64_t k)
{
    unsigned __int128 v = (unsigned __int128)k * k * 5;
    uint64_t s = isqrt_u128_to_u64(v);
    return (s + k) / 2;
}

static int A190439_A190436(uint64_t m)
{
    uint64_t t1 = A190439_floor_phi(3 * m + 2);
    uint64_t t2 = A190439_floor_phi(m);
    return (int)(t1 - 3 * t2 - 3);
}

seq_t a(idx_t n)
{
    uint64_t count = 0, m = 0;
    while (count < n) {
        m++;
        if (A190439_A190436(m) == 2) count++;
    }
    return (seq_t)m;
}
