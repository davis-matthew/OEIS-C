/*
 * A049742  a(n)=T(n,n+2), array T as in A049735.
 * https://oeis.org/A049742
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of lattice points (x,y) with x^2+y^2 <=
 *            n^2+(n+2)^2
 * Range:     u8 n <= 5, u16 n <= 38, u32 n <= 38, u64 n <= 38, u128 n <= 38,
 *            big any n
 * Validated: partial, pass, 39 terms through n = 38 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t N = (seq_t)n;
    seq_t R = N * N + (N + 2) * (N + 2);
    seq_t y = 2 * N + 2;
    seq_t count = 0;
    for (seq_t x = 0; x * x <= R; ++x) {
        while (y > 0 && x * x + y * y > R)
            --y;
        seq_t c = 2 * y + 1;
        if (x == 0)
            count += c;
        else
            count += 2 * c;
    }
    return count;
}
