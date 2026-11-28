/*
 * A188018  Positions of 0 in A188017; complement of A188019.
 * https://oeis.org/A188018
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A188017(m) = 0, where A188017(m) =
 *            floor(m*r) - floor((m-6)*r) - 9, r=(1+sqrt(5))/2; found by an
 *            incremental scan using integer arithmetic
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    int64_t h[6];
    /* h[m%6] holds floor((m-6)*r); initially floor(m*r) for m = -5..0 */
    h[1] = -9; h[2] = -7; h[3] = -5; h[4] = -4; h[5] = -2; h[0] = 0;

    uint64_t m = 0;
    uint64_t s = 0;          /* floor(sqrt(5) * m) */
    idx_t count = 0;
    while (1) {
        m++;
        s += 2;
        {
            unsigned __int128 mm5 = (unsigned __int128)5 * m * m;
            while ((unsigned __int128)(s + 1) * (s + 1) <= mm5) s++;
        }
        int64_t f = (int64_t)((m + s) >> 1);
        unsigned slot = (unsigned)(m % 6);
        int64_t v = f - h[slot] - 9;
        h[slot] = f;
        if (v == 0) {
            count++;
            if (count == n) return (seq_t)m;
        }
    }
}
