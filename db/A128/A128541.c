/*
 * A128541  Triangle, A097806 * A127647, read by rows.
 * https://oeis.org/A128541
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,c) = A097806(r,c)*Fibonacci(c+1), i.e. T(r,r) = F(r+1),
 *            T(r,r-1) = F(r), else 0; read by rows, F(1)=F(2)=1
 * Range:     u8 n <= 103, u16 n <= 323, u32 n <= 1174, u64 n <= 4463,
 *            u128 n <= 5150, big any n
 * Validated: full, pass, 5151 terms through n = 5150 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A128541_fib(idx_t m)
{
    seq_t x = 0, y = 1;
    for (idx_t i = 0; i < m; i++) {
        seq_t t = x + y;
        x = y;
        y = t;
    }
    return x;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (n >= r + 1) {
        n -= r + 1;
        r++;
    }
    idx_t c = n;
    if (c == r)
        return A128541_fib(r + 1);
    if (r >= 1 && c == r - 1)
        return A128541_fib(r);
    return (seq_t)0;
}
