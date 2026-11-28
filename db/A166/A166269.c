/*
 * A166269  Bisection 2n+1 of A166050.
 * https://oeis.org/A166269
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign
 * Formula:   a(n) = A166050(2n+1) = Sum_{i=0}^{4n+3} J(i, 24n+19), J = Jacobi
 *            symbol
 * Range:     i8 n <= 6439, i16 n <= 16383, i32 n <= 16383, i64 n <= 16383,
 *            i128 n <= 16383, big any n
 * Validated: full, pass, 16384 terms through n = 16383 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A166269_jacobi(uint64_t x, uint64_t m)
{
    if (m == 0) return 0;
    x %= m;
    if (x == 0) return 0;
    int result = 1;
    while (x != 0) {
        while ((x & 1) == 0) {
            x >>= 1;
            uint64_t r = m & 7;
            if (r == 3 || r == 5) result = -result;
        }
        uint64_t t = x; x = m; m = t;
        if ((x & 3) == 3 && (m & 3) == 3) result = -result;
        x %= m;
    }
    return (m == 1) ? result : 0;
}

seq_t a(idx_t n)
{
    uint64_t k = 24u * (uint64_t)n + 19u;
    uint64_t limit = 4u * (uint64_t)n + 3u;
    seq_t sum = 0;
    for (uint64_t i = 0; i <= limit; ++i) {
        sum += (seq_t)A166269_jacobi(i, k);
    }
    return sum;
}
