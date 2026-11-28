/*
 * A107449  Irregular triangle T(n, k) = 10 - ( (b(n) + k^2 + k + 1) mod 10 ),
 *          where b(n) = A056486(n-1) - (1/2)*[n=1], for n >= 1 and 1 <= k <=
 *          b(n) - 1, read by rows.
 * https://oeis.org/A107449
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabf, less
 * Formula:   T(n,k) = 10 - ((b(n) + k^2 + k + 1) mod 10), b(1)=2,
 *            b(n)=A056486(n-1) for n>=2, 1<=k<=b(n)-1; a(n) is the n-th entry
 *            reading rows. A056486(m)=2^(m+1) if m odd, 5*2^(m-1) if m even
 * Range:     u8 n <= 2206, u16 n <= 2206, u32 n <= 2206, u64 n <= 2206,
 *            u128 n <= 2206, big any n
 * Validated: full, pass, 2206 terms through n = 2206 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static uint64_t A107449_A056486(uint64_t m)
{
    if (m & 1) return ((uint64_t)1) << (m + 1);
    return ((uint64_t)5) * (((uint64_t)1) << (m - 1));
}

seq_t a(idx_t n)
{
    uint64_t pos = (uint64_t)n;
    uint64_t row = 1;
    uint64_t b = 2;
    uint64_t len = 1;
    while (pos > len) {
        pos -= len;
        row++;
        b = A107449_A056486(row - 1);
        len = b - 1;
    }
    uint64_t k = pos % 10;
    uint64_t r = ((b % 10) + k * k + k + 1) % 10;
    return (seq_t)(10 - r);
}
