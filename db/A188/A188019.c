/*
 * A188019  Positions of 1 in A188017; complement of A188018.
 * https://oeis.org/A188019
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A188017(m) = 1, where A188017(m) =
 *            floor(m*r) - floor((m-6)*r) - 9, r = (1+sqrt(5))/2; found by a
 *            linear scan using integer arithmetic
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static unsigned __int128 A188019_isqrt(unsigned __int128 x)
{
    unsigned __int128 res = 0;
    unsigned __int128 bit = (unsigned __int128)1 << 126;
    while (bit > x) bit >>= 2;
    while (bit) {
        if (x >= res + bit) {
            x -= res + bit;
            res = (res >> 1) + bit;
        } else {
            res >>= 1;
        }
        bit >>= 2;
    }
    return res;
}

static int64_t A188019_floor_phi_pos(uint64_t m)
{
    unsigned __int128 s = A188019_isqrt((unsigned __int128)5 * m * m);
    return (int64_t)(((unsigned __int128)m + s) >> 1);
}

static int64_t A188019_floor_phi(int64_t m)
{
    if (m == 0) return 0;
    if (m > 0) return A188019_floor_phi_pos((uint64_t)m);
    return -(A188019_floor_phi_pos((uint64_t)(-m)) + 1);
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    int64_t m = 0;
    while (count < n) {
        m++;
        int64_t v = A188019_floor_phi(m) - A188019_floor_phi(m - 6) - 9;
        if (v == 1) count++;
    }
    return (seq_t)m;
}
