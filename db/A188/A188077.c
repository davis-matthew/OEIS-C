/*
 * A188077  Positions of 0 in A188076; complement of A188078.
 * https://oeis.org/A188077
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   search: a(n) = n-th m >= 1 with [m*r]-[5*r]-[m*r-5*r] = 0, r =
 *            sqrt(3), [ ] = floor
 * Range:     u8 n <= 75, u16 n <= 75, u32 n <= 75, u64 n <= 75, u128 n <= 75,
 *            big any n
 * Validated: partial, pass, 75 terms through n = 75 (2026-11-21)
 * Helpers:   isqrt_u128
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/isqrt_u128.h"

/* floor(m*sqrt(3)) for m >= 0, computed exactly in native 128-bit */
static unsigned __int128 A188077_fl(uint64_t m)
{
    unsigned __int128 mm = (unsigned __int128)m;
    return isqrt_u128((unsigned __int128)3 * mm * mm);
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    for (;;)
    {
        m++;
        bool zero;
        if (m < 5)
        {
            /* a(m) = [m r] + [(5-m) r] - 7 for m < 5 (r irrational) */
            unsigned __int128 s = A188077_fl(m) + A188077_fl(5 - m);
            zero = (s == 7);
        }
        else
        {
            /* a(m) = [m r] - 8 - [(m-5) r], since [5 r] = 8 */
            unsigned __int128 v1 = A188077_fl(m);
            unsigned __int128 v2 = A188077_fl(m - 5);
            zero = (v1 == v2 + 8);
        }
        if (zero)
        {
            count++;
            if (count == (uint64_t)n)
                return (seq_t)m;
        }
    }
}
