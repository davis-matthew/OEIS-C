/*
 * A190437  Positions of 0 in A190436.
 * https://oeis.org/A190437
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A190436, where A190436(m) =
 *            floor((3m+2)*phi) - 3*floor(m*phi) - 3; found by a linear scan
 *            over m
 * Range:     u8 n <= 65, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_u128_to_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128_to_u64.h"

static uint64_t A190437_fl_phi(uint64_t k)
{
    unsigned __int128 v = (unsigned __int128)k * k * 5;
    uint64_t s = isqrt_u128_to_u64(v);
    return (s + k) / 2;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        uint64_t t1 = A190437_fl_phi(3 * m + 2);
        uint64_t t2 = A190437_fl_phi(m);
        if (t1 == 3 * t2 + 3) count++;
    }
    return (seq_t)m;
}
