/*
 * A049729  a(n)=T(n,n+1), array T as in A049723.
 * https://oeis.org/A049729
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n+1) = number of lattice points (x,y), y >= 0, with
 *            x^2+y^2 <= n^2+(n+1)^2 (T as in A049723); counted by a
 *            two-pointer scan over y
 * Range:     u8 n <= 8, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t i = (seq_t)n;
    seq_t j = (seq_t)n + 1;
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
        sum += 2 * x + 1;
    }
    return sum;
}
