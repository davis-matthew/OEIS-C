/*
 * A190429  Positions of 1 in A190427.
 * https://oeis.org/A190429
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = index of the n-th 1 in A190427, where A190427(m) =
 *            floor((2m+1)*phi) - 2*floor(m*phi) - 1; found by a linear scan
 *            over m
 * Range:     u8 n <= 2, u16 n <= 29, u32 n <= 3663, u64 n <= 10000,
 *            u128 n <= 10000, big n <= 6443
 * Validated: full, timeout, 6443 terms through n = 6443 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190429_floor_sqrt(seq_t x)
{
    seq_t lo = 0, hi = 1;
    while (hi * hi <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        if (mid * mid <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

static seq_t A190429_floor_phi(idx_t k)
{
    seq_t kk = (seq_t)k;
    seq_t sq = kk * kk * (seq_t)5;
    seq_t s = A190429_floor_sqrt(sq);
    return (kk + s) >> 1;
}

static seq_t A190429_A190427(idx_t m)
{
    seq_t fn = A190429_floor_phi(m);
    seq_t f2 = A190429_floor_phi(2 * m + 1);
    return f2 - (fn << 1) - 1;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n)
    {
        m++;
        if (A190429_A190427(m) == (seq_t)1)
            count++;
    }
    return (seq_t)m;
}
