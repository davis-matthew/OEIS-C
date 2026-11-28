/*
 * A144154  A Fibonacci triangle, row sums = A023610.
 * https://oeis.org/A144154
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   T(r,k) = Fibonacci(r-k+2) * Fibonacci(k), 1<=k<=r; a(n) = T(r,k)
 *            where n = r(r-1)/2 + k
 * Range:     u8 n <= 66, u16 n <= 66, u32 n <= 66, u64 n <= 66, u128 n <= 66,
 *            big any n
 * Validated: partial, pass, 66 terms through n = 66 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static seq_t A144154_fib(idx_t n) {
    seq_t f1 = 1, f2 = 1, f3;
    if (n <= 2) return (seq_t)1;
    for (idx_t i = 3; i <= n; ++i) {
        f3 = f1 + f2;
        f1 = f2;
        f2 = f3;
    }
    return f2;
}

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t r = 1;
    while (n > r) {
        n -= r;
        r++;
    }
    idx_t k = n;
    return A144154_fib(r - k + 2) * A144154_fib(k);
}
