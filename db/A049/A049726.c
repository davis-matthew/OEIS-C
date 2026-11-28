/*
 * A049726  a(n) = Sum_{i=0..floor(n/2)} T(2i,n-2i), array T as in A049723.
 * https://oeis.org/A049726
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..floor(n/2)} T(2i, n-2i), where T(i,j) =
 *            Sum_{y=0..floor(sqrt(i^2+j^2))} (2*floor(sqrt(i^2+j^2-y^2)) + 1)
 *            (A049723)
 * Range:     u8 n <= 7, u16 n <= 37, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A049726_T(seq_t i, seq_t j)
{
    seq_t r2 = i * i + j * j;
    seq_t r = 0;
    while ((r + 1) * (r + 1) <= r2)
        r++;
    seq_t sum = 0;
    seq_t x = r;
    for (seq_t y = 0; y <= r; y++)
    {
        seq_t rem = r2 - y * y;
        while (x > 0 && x * x > rem)
            x--;
        sum += (seq_t)2 * x + 1;
    }
    return sum;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (idx_t i = 0; 2 * i <= n; i++)
    {
        total += A049726_T((seq_t)(2 * i), (seq_t)(n - 2 * i));
    }
    return total;
}
