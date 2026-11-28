/*
 * A226973  Difference between n! and the largest cube < n!.
 * https://oeis.org/A226973
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n! - floor((n!)^(1/3))^3 * (OEIS A226973)
 * Range:     u8 n <= 7, u16 n <= 10, u32 n <= 16, u64 n <= 27, u128 n <= 34,
 *            big any n
 * Validated: full, pass, 500 terms through n = 500 (2026-11-22)
 * Helpers:   ipow_i32, ipow_idx
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/ipow_i32.h"
#include "../utils/ipow_idx.h"

/* Floor cube root by binary search */
static inline seq_t floor_cube_root(seq_t x)
{
    seq_t lo = 0, hi = 1;
    /* raise hi until hi^3 > x */
    while (ipow_i32(hi, 3) <= x)
        hi <<= 1;
    while (lo < hi)
    {
        seq_t mid = (lo + hi) >> 1;
        seq_t mid3 = ipow_i32(mid, 3);
        if (mid3 <= x)
            lo = mid + 1;
        else
            hi = mid;
    }
    return lo - 1;
}

/* Compute factorial using 128‑bit arithmetic when possible,
   falling back to seq_t multiplication for larger n.  The
   128‑bit method works for all builds and avoids overflow in
   the 64‑bit case for n ≤ 34 (where the final result still
   fits in uint64_t).  For n > 34 the factorial is computed
   with seq_t; this path is only exercised when seq_t can
   represent the exact factorial (i.e., the arbitrary‑precision
   build). */
seq_t a(idx_t n)
{
    if (n == 1) return (seq_t)1;   /* OEIS offset 1 */

    /* ----- small n: use 128‑bit intermediate ----- */
    if (n <= 34) {
        unsigned __int128 fact = 1;
        for (idx_t i = 2; i <= n; ++i)
            fact *= (unsigned __int128)i;

        /* binary search for floor(cuberoot(fact)): fact < 2^128, so the
           root is below 2^43; test mid^3 <= fact as mid^2 <= fact / mid so
           nothing overflows (the old search started at hi = fact and its
           mid^3 overflowed at n = 33, 34) */
        unsigned __int128 lo = 0, hi = (unsigned __int128)1 << 43;
        while (lo < hi) {
            unsigned __int128 mid = (lo + hi + 1) >> 1;
            if (mid * mid <= fact / mid) lo = mid;
            else                          hi = mid - 1;
        }
        unsigned __int128 m   = lo;
        unsigned __int128 cube = m * m * m;
        unsigned __int128 diff = fact - cube;
        return (seq_t)diff;
    }

    /* ----- larger n: rely on seq_t for exact arithmetic ----- */
    seq_t fact = (seq_t)1;
    for (idx_t i = 2; i <= n; ++i)
        fact *= (seq_t)i;

    seq_t m   = floor_cube_root(fact);
    seq_t cube = ipow_idx(m, 3);
    return fact - cube;
}
