/*
 * A188073  Positions of 1 in A188071; complement of A188072.
 * https://oeis.org/A188073
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = smallest m with C(m) >= n, where C(m) = floor(m*sqrt(3))
 *            + floor((m-1)*sqrt(3)) - 3*m + 2 counts the 1s in A188071 up to
 *            m; found by binary search (floor(k*sqrt(3)) = isqrt(3*k^2))
 * Range:     u8 n <= 4, u16 n <= 68, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static seq_t A188073_fl(idx_t k)
{
    seq_t p = (seq_t)k;
    p = p * p * 3;
    return isqrt_seq(p);
}

static seq_t A188073_count(idx_t m)
{
    seq_t s = A188073_fl(m) + A188073_fl(m - 1) + 2;
    return s - (seq_t)m * 3;
}

seq_t a(idx_t n)
{
    idx_t lo = 2, hi = 3 * n + 4;
    seq_t target = (seq_t)n;
    while (lo < hi) {
        idx_t mid = lo + (hi - lo) / 2;
        if (A188073_count(mid) >= target)
            hi = mid;
        else
            lo = mid + 1;
    }
    return (seq_t)lo;
}
