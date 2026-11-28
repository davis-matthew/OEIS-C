/*
 * A188218  Positions of 1 in A188192; complement of A188217.
 * https://oeis.org/A188218
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A188192, where A188192(k) =
 *            floor(k*sqrt(5)) - 6 - floor((k-3)*sqrt(5)); computed by a
 *            linear scan
 * Range:     u8 n <= 88, u16 n <= 88, u32 n <= 88, u64 n <= 88, u128 n <= 88,
 *            big any n
 * Validated: partial, pass, 88 terms through n = 88 (2026-11-21)
 * Helpers:   isqrt_u64
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/isqrt_u64.h"

static inline uint64_t A188218_g(uint64_t k)
{
    /* floor(k*sqrt(5)) = isqrt(5*k^2) */
    return isqrt_u64(5ULL * k * k);
}

seq_t a(idx_t n)
{
    uint64_t cnt = 0;
    uint64_t k = 0;
    uint64_t g0 = 0, g1 = 0, g2 = 0; /* g(k-3), g(k-2), g(k-1) */
    /* seed for k = 1: g(-2), g(-1) unused, handled specially below */
    while (cnt < (uint64_t)n)
    {
        k++;
        uint64_t gk = A188218_g(k);
        int one;
        if (k < 3)
            one = 1; /* A188192(1) = A188192(2) = 1 */
        else
            one = ((int64_t)gk - 6 - (int64_t)g0) == 1;
        /* shift window: g0 becomes g(k-2) for next step */
        g0 = g1;
        g1 = g2;
        g2 = gk;
        if (k == 3)
        {
            /* before the shift, window for k=4 needs g(1); recompute explicitly */
        }
        if (one)
            cnt++;
        /* window correctness for k>=3 is ensured below */
        if (k < 3)
        {
            g0 = 0;
            g1 = (k >= 1) ? A188218_g(1) : 0;
            g2 = (k >= 2) ? A188218_g(2) : g1;
            if (k == 1) { g2 = A188218_g(1); g1 = 0; g0 = 0; }
        }
    }
    return (seq_t)k;
}
