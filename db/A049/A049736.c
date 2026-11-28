/*
 * A049736  a(n) = Sum_{i=0..n} T(i,n-i), array T as in A049735.
 * https://oeis.org/A049736
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} T(i,n-i), where T(i,j) = number of lattice
 *            points (x,y) with x^2+y^2 <= i^2+j^2 (A049735); computed by
 *            direct counting
 * Range:     u8 n <= 4, u16 n <= 30, u32 n <= 35, u64 n <= 35, u128 n <= 35,
 *            big any n
 * Validated: partial, pass, 36 terms through n = 35 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A049736_count(seq_t R)
{
    idx_t y = 0;
    while ((seq_t)(y + 1) * (seq_t)(y + 1) <= R)
        y++;
    idx_t m = y;
    seq_t count = 0;
    for (idx_t x = 0; x <= m; ++x)
    {
        seq_t xx = (seq_t)x * (seq_t)x;
        while (y > 0 && (seq_t)y * (seq_t)y + xx > R)
            y--;
        seq_t contrib = (seq_t)2 * (seq_t)y + 1;
        if (x == 0)
            count += contrib;
        else
            count += (seq_t)2 * contrib;
    }
    return count;
}

seq_t a(idx_t n)
{
    seq_t total = 0;
    for (idx_t i = 0; i <= n; ++i)
    {
        idx_t j = n - i;
        seq_t R = (seq_t)i * (seq_t)i + (seq_t)j * (seq_t)j;
        total += A049736_count(R);
    }
    return total;
}
