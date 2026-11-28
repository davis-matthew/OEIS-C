/*
 * A049731  a(n)=T(n,n+3), array T as in A049723.
 * https://oeis.org/A049731
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+3) = Sum_{y=0..floor(sqrt(r2))}
 *            (2*floor(sqrt(r2-y^2))+1), where r2 = n^2+(n+3)^2 (lattice
 *            points with y>=0 in the circle)
 * Range:     u8 n <= 7, u16 n <= 40, u32 n <= 40, u64 n <= 40, u128 n <= 40,
 *            big any n
 * Validated: partial, pass, 41 terms through n = 40 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t i = (seq_t)n;
    seq_t j = (seq_t)n + 3;
    seq_t r2 = i * i + j * j;

    seq_t r = 0;
    while ((r + 1) * (r + 1) <= r2)
        ++r;

    seq_t x = r;
    seq_t sum = 0;
    for (seq_t y = 0; y <= r; ++y)
    {
        while (x * x + y * y > r2)
            --x;
        sum += (seq_t)2 * x + 1;
    }
    return sum;
}
