/*
 * A103747  Trajectory of 2 under repeated application of the map n ->
 *          A102370(n).
 * https://oeis.org/A103747
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(1) = 2, a(n) = A102370(a(n-1)); computed by direct iteration
 *            of the map
 * Range:     u8 n <= 32, u16 n <= 1000, u32 n <= 1000, u64 n <= 1000,
 *            u128 n <= 1000, big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A103747_map(seq_t m)
{
    seq_t r = m;
    seq_t pow = 2;
    for (unsigned k = 1; k < 200; ++k)
    {
        seq_t s = m + (seq_t)k;
        if (pow > s) break;
        if ((s % pow) == 0) r += pow;
        seq_t nx = pow * 2;
        if (nx <= pow) break;
        pow = nx;
    }
    return r;
}

seq_t a(idx_t n)
{
    static idx_t cur_n = 0;
    static seq_t cur_v = 0;
    if (cur_n == 0 || n < cur_n)
    {
        cur_n = 1;
        cur_v = 2;
    }
    while (cur_n < n)
    {
        cur_v = A103747_map(cur_v);
        ++cur_n;
    }
    return cur_v;
}
