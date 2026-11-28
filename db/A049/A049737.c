/*
 * A049737  a(n) = Sum_{i=0..2n} (-1)^i * T(i,2n-i), array T as in A049735.
 * https://oeis.org/A049737
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..2n} (-1)^i * T(i,2n-i), T(i,j) = #{(x,y) in Z^2
 *            : x^2+y^2 <= i^2+j^2} (A049735); computed by direct lattice
 *            counting
 * Range:     u8 n <= 4, u16 n <= 37, u32 n <= 37, u64 n <= 37, u128 n <= 37,
 *            big any n
 * Validated: partial, pass, 38 terms through n = 37 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

static seq_t A049737_count(seq_t i, seq_t j)
{
    seq_t R = i * i + j * j;
    seq_t y = i + j;
    while (y * y > R)
        y--;
    seq_t m = y;
    seq_t total = 0;
    for (seq_t x = 0; x <= m; x++) {
        while (x * x + y * y > R)
            y--;
        seq_t c = 2 * y + 1;
        if (x == 0)
            total += c;
        else
            total += 2 * c;
    }
    return total;
}

seq_t a(idx_t n)
{
    seq_t pos = 0, neg = 0;
    seq_t N2 = (seq_t)n * 2;
    for (seq_t i = 0; i <= N2; i++) {
        seq_t t = A049737_count(i, N2 - i);
        if ((i & 1) == 0)
            pos += t;
        else
            neg += t;
    }
    return pos - neg;
}
