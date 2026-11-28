/*
 * A190888  Positions of 1 in A190886.
 * https://oeis.org/A190888
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th k >= 1 with A190886(k) = 1, where A190886(k) =
 *            floor(sqrt(125*k^2)) - 5*floor(sqrt(5*k^2)); found by scanning k
 *            upward
 * Range:     u8 n <= 1, u16 n <= 4, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A190888_floor_sqrt(seq_t x)
{
    if (x < 2)
        return x;
    seq_t r = x / 2 + 1;
    seq_t y = (r + x / r) / 2;
    while (y < r)
    {
        r = y;
        y = (r + x / r) / 2;
    }
    return r;
}

static seq_t A190888_A190886_a(seq_t k)
{
    seq_t k2 = k * k;
    seq_t f5 = A190888_floor_sqrt((seq_t)5 * k2);
    seq_t f125 = A190888_floor_sqrt((seq_t)125 * k2);
    return f125 - 5 * f5;
}

seq_t a(idx_t n)
{
    seq_t k = 0;
    idx_t count = 0;
    while (count < n)
    {
        k++;
        if (A190888_A190886_a(k) == 1)
            count++;
    }
    return k;
}
