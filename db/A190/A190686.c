/*
 * A190686  Positions of 2 in A190683.
 * https://oeis.org/A190686
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 2 in A190683, where A190683(m) =
 *            floor((3m+1)*sqrt(3)) - 3*floor(m*sqrt(3)) - 1; found by
 *            scanning m = 1, 2, ... with exact integer square roots
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <math.h>

typedef unsigned __int128 A190686_u128;

static A190686_u128 A190686_isqrt(A190686_u128 x)
{
    A190686_u128 r = (A190686_u128)sqrtl((long double)x);
    while (r * r > x) r--;
    while ((r + 1) * (r + 1) <= x) r++;
    return r;
}

static bool A190686_is_two(uint64_t m)
{
    A190686_u128 mm = (A190686_u128)m;
    A190686_u128 s2 = A190686_isqrt(3 * mm * mm);
    A190686_u128 n3 = 3 * mm + 1;
    A190686_u128 s1 = A190686_isqrt(3 * n3 * n3);
    A190686_u128 v = s1 - 3 * s2 - 1;
    return v == 2;
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0, m = 0;
    while (cnt < (uint64_t)n) {
        m++;
        if (A190686_is_two(m)) cnt++;
    }
    return (seq_t)m;
}
