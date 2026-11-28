/*
 * A188045  Positions of 0 in A188044; complement of A188046.
 * https://oeis.org/A188045
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with floor(m*sqrt(2)) - floor((m-4)*sqrt(2))
 *            - 5 = 0 (positions of 0 in A188044); found by scanning m upward
 * Range:     u8 n <= 88, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A188045_fl(uint64_t m)
{
    /* floor(m*sqrt(2)) = floor(sqrt(2*m*m)) */
    unsigned __int128 t = (unsigned __int128)m * m * 2;
    uint64_t x = (uint64_t)((double)m * 1.4142135623730951);
    while ((unsigned __int128)x * x > t) x--;
    while ((unsigned __int128)(x + 1) * (x + 1) <= t) x++;
    return x;
}

static int A188045_val(uint64_t m)
{
    uint64_t fn = A188045_fl(m);
    if (m >= 4)
        return (int)(fn - 5 - A188045_fl(m - 4));
    return (int)(fn + A188045_fl(4 - m) - 4);
}

seq_t a(idx_t n)
{
    uint64_t count = 0, m = 0;
    while (count < (uint64_t)n) {
        m++;
        if (A188045_val(m) == 0)
            count++;
    }
    return (seq_t)m;
}
