/*
 * A049746  a(n)=T(n,3), array T as in A049735.
 * https://oeis.org/A049746
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,3) = number of lattice points (x,y) with x^2+y^2 <=
 *            n^2+9 (A049735 column j=3); computed by a direct two-pointer
 *            count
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
    seq_t R = (seq_t)n * (seq_t)n + 9;
    long long m = (long long)n + 3;
    while ((seq_t)m * (seq_t)m > R)
        m--;
    long long y = m;
    seq_t count = 0;
    for (long long x = 0; x <= m; x++) {
        seq_t x2 = (seq_t)x * (seq_t)x;
        while (y > 0 && x2 + (seq_t)y * (seq_t)y > R)
            y--;
        seq_t row = (seq_t)2 * (seq_t)y + 1;
        if (x == 0)
            count += row;
        else
            count += (seq_t)2 * row;
    }
    return count;
}
