/*
 * A099056  A bisection of A054519.
 * https://oeis.org/A099056
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A054519(2n+1) = 1 + Sum_{i=1..2n+1} d(i), d = A000005;
 *            computed via sum_{k<=m} floor(m/k) = 2*Sum_{k<=sqrt(m)}
 *            floor(m/k) - floor(sqrt(m))^2
 * Range:     u8 n <= 29, u16 n <= 54, u32 n <= 54, u64 n <= 54, u128 n <= 54,
 *            big any n
 * Validated: partial, pass, 55 terms through n = 54 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>

seq_t a(idx_t n)
{
    idx_t m = 2 * n + 1;
    seq_t sum = 0;
    idx_t s = 0;
    for (idx_t k = 1; k <= m / k; ++k)
    {
        sum += (seq_t)(m / k);
        s = k;
    }
    sum = sum * 2 - (seq_t)s * (seq_t)s;
    return sum + 1;
}
