/*
 * A187968  Positions of 1 in A187967; complement (conjectured) of A098021.
 * https://oeis.org/A187968
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n + k, where k = max{k >= 0 : b(k) - k < n} and b(k) = 3k
 *            + 2*floor(k*sqrt(2)) (A098021). This is the n-th number not in
 *            A098021. Binary search on k
 * Range:     u8 n <= 46, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   isqrt_seq
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_seq.h"

static seq_t A187968_b(seq_t k)
{
    if (k == 0)
        return 0;
    return (seq_t)3 * k + (seq_t)2 * isqrt_seq((seq_t)2 * k * k);
}

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t lo = 0, hi = N;
    while (lo < hi)
    {
        seq_t mid = lo + (hi - lo + 1) / 2;
        if (A187968_b(mid) - mid < N)
            lo = mid;
        else
            hi = mid - 1;
    }
    return N + lo;
}
