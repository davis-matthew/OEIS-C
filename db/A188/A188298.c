/*
 * A188298  Positions of 0 in A188297; complement of A188299.
 * https://oeis.org/A188298
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A188297(m) = 0, where A188297(m) =
 *            floor(m*r) - floor((m-2)*r) - 1, r = 1/sqrt(2) (for m <= 2 it is
 *            0). Computed by scanning m upward; floor(m*r) =
 *            isqrt(floor(m^2/2))
 * Range:     u8 n <= 150, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u128.h"

static uint64_t A188298_fl(uint64_t m)
{
    unsigned __int128 t = ((unsigned __int128)m * m) >> 1;
    return (uint64_t)isqrt_u128(t);
}

static int A188298_is_zero(uint64_t m)
{
    if (m < 3) return 1;
    return (A188298_fl(m) - A188298_fl(m - 2)) == 1;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A188298_is_zero(m)) count++;
    }
    return (seq_t)m;
}
