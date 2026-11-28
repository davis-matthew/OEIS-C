/*
 * A190244  Positions of 1 in A190242; complement of A190243.
 * https://oeis.org/A190244
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A190242(m) = 1, where A190242(m) =
 *            floor(m*(sqrt(2)+sqrt(3))) - floor(m*sqrt(2)) -
 *            floor(m*sqrt(3)); found by scanning m upward and counting
 * Range:     u8 n <= 3, u16 n <= 38, u32 n <= 5500, u64 n <= 5500,
 *            u128 n <= 5500, big any n
 * Validated: full, pass, 5500 terms through n = 5500 (2026-11-26)
 * Helpers:   ipow_i32
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow_i32.h"

static inline seq_t A190242_floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (ipow_i32(hi, 2) <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        seq_t mid2 = mid * mid;
        if (mid2 <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static seq_t A190242_a(idx_t n)
{
    seq_t nn = (seq_t)n;
    seq_t nn2 = nn * nn;
    seq_t au = A190242_floor_sqrt((seq_t)2 * nn2);
    seq_t av = A190242_floor_sqrt((seq_t)3 * nn2);

    seq_t T = au + av + (seq_t)1;

    unsigned long long Tll = (unsigned long long)T;
    unsigned long long n2ll = (unsigned long long)nn2;
    long long C_val = (long long)(Tll * Tll) - 5LL * (long long)n2ll;

    if (C_val <= 0)
        return (seq_t)1;

    __int128 C128 = (__int128)C_val;
    unsigned __int128 lhs = (unsigned __int128)C128 * (unsigned __int128)C128;
    unsigned __int128 rhs = (unsigned __int128)24 *
                           (unsigned __int128)n2ll * (unsigned __int128)n2ll;

    return (lhs <= rhs) ? (seq_t)1 : (seq_t)0;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        if (A190242_a(m) == (seq_t)1)
            count++;
    }
    return (seq_t)m;
}
