/*
 * A049744  a(n)=T(n,1), array T as in A049735.
 * https://oeis.org/A049744
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = number of lattice points (x,y) with x^2+y^2 <= n^2+1,
 *            i.e. T(n,1) in A049735; computed by a two-pointer column scan
 * Range:     u8 n <= 8, u16 n <= 41, u32 n <= 41, u64 n <= 41, u128 n <= 41,
 *            big any n
 * Validated: partial, pass, 42 terms through n = 41 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t R = n * n + 1;
    long long y = (long long)n + 1;
    seq_t count = 0;
    for (idx_t x = 0; x * x <= R; ++x) {
        idx_t xx = x * x;
        while (y >= 0 && xx + (idx_t)y * (idx_t)y > R)
            --y;
        if (y < 0)
            break;
        seq_t contrib = (seq_t)2 * (seq_t)(idx_t)y + 1;
        if (x == 0)
            count += contrib;
        else
            count += (seq_t)2 * contrib;
    }
    return count;
}
