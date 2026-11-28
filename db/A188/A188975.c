/*
 * A188975  Positions of 1 in A188973; complement of A188974.
 * https://oeis.org/A188975
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of n-th 1 in A188973, where A188973(1)=0,
 *            A188973(m)=A188973(sqrt(m)) if m is a square, else
 *            1-A188973(m-floor(sqrt(m))). Computed by a linear scan over m
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static idx_t A188975_isqrt(idx_t n)
{
    idx_t lo = 0, hi = (idx_t)1 << 32, res = 0;
    if (hi > n) hi = n;
    while (lo <= hi) {
        idx_t mid = lo + ((hi - lo) >> 1);
        unsigned __int128 sq = (unsigned __int128)mid * mid;
        if (sq == n) return mid;
        if (sq < n) { res = mid; lo = mid + 1; }
        else { if (mid == 0) break; hi = mid - 1; }
    }
    return res;
}

static unsigned A188975_bit(idx_t n)
{
    unsigned invert = 0;
    idx_t m = n;
    while (m != 1) {
        idx_t s = A188975_isqrt(m);
        if (s * s == m) m = s;
        else { invert ^= 1; m = m - s; }
    }
    return invert;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 1;
    while (count < n) {
        m++;
        if (A188975_bit(m)) count++;
    }
    return (seq_t)m;
}
