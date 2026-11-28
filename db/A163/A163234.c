/*
 * A163234  Inverse permutation to A163233.
 * https://oeis.org/A163234
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A001477bi(A006068(A059905(n)), A006068(A059906(n))), with
 *            A001477bi(x,y) = (((x+y)^2)+x+(3y))/2 = T(x+y) + y, T(s) =
 *            s(s+1)/2
 * Range:     u8 n <= 95, u16 n <= 4095, u32 n <= 4095, u64 n <= 4095,
 *            u128 n <= 4095, big any n
 * Validated: full, pass, 4096 terms through n = 4095 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A163234_gray_inv(uint64_t v)
{
    uint64_t r = v, s = v;
    while (s) {
        s >>= 1;
        r ^= s;
    }
    return (seq_t)r;
}

seq_t a(idx_t n)
{
    uint64_t t = (uint64_t)n;
    uint64_t ex = 0, ey = 0;
    int pos = 0;
    while (t) {
        ex |= (t & 1ULL) << pos;
        ey |= ((t >> 1) & 1ULL) << pos;
        t >>= 2;
        pos++;
    }
    seq_t x = A163234_gray_inv(ex);
    seq_t y = A163234_gray_inv(ey);
    seq_t s = x + y;
    seq_t tri;
    if ((s & 1) == 0)
        tri = (s / 2) * (s + 1);
    else
        tri = s * ((s + 1) / 2);
    return tri + y;
}
