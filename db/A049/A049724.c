/*
 * A049724  a(n) = Sum_{i=0..n} T(i,n-i), array T as in A049723.
 * https://oeis.org/A049724
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), T(i,j) =
 *            Sum_{y=0..floor(sqrt(i^2+j^2))} (2*floor(sqrt(i^2+j^2-y^2)) + 1)
 * Range:     u8 n <= 5, u16 n <= 35, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A049724_T(idx_t i, idx_t j)
{
    seq_t r2 = (seq_t)i * (seq_t)i + (seq_t)j * (seq_t)j;
    seq_t r = 0;
    while ((r + 1) * (r + 1) <= r2)
        r++;
    seq_t x = r;
    seq_t sum = 0;
    for (seq_t y = 0; y <= r; y++)
    {
        seq_t rem = r2 - y * y;
        while (x * x > rem)
            x--;
        sum += 2 * x + 1;
    }
    return sum;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (idx_t i = 0; i <= n; i++)
        total += A049724_T(i, n - i);
    return total;
}
