/*
 * A202503  Fibonacci self-fission matrix, by antidiagonals.
 * https://oeis.org/A202503
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   F = P*Q (matrix product) read by antidiagonals, with P(i,j) =
 *            Fibonacci(i-j+2) for i >= j (A202502) and Q(i,j) =
 *            Fibonacci(j-i+1) for j >= i (A202451); so F(r,c) =
 *            Sum_{i=1..min(r,c)} Fibonacci(r-i+2)*Fibonacci(c-i+1), and a(n)
 *            walks each antidiagonal from F(1,d) down to F(d,1)
 * Range:     u8 n <= 67, u16 n <= 67, u32 n <= 67, u64 n <= 67, u128 n <= 67,
 *            big any n
 * Validated: partial, pass, 67 terms through n = 67 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdbool.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;

    /* antidiagonal d: d(d-1)/2 < n <= d(d+1)/2 */
    idx_t d = 1;
    while (d * (d + 1) / 2 < n) ++d;
    idx_t k = n - d * (d - 1) / 2;   /* 1..d */
    idx_t r = k;
    idx_t c = d + 1 - k;

    idx_t m = d + 3;
    seq_t *f = mem_new(seq_t, m);
    f[0] = 0;
    f[1] = 1;
    for (idx_t i = 2; i < m; ++i) f[i] = f[i - 1] + f[i - 2];

    idx_t lim = (r < c) ? r : c;
    seq_t sum = 0;
    for (idx_t i = 1; i <= lim; ++i) {
        sum += f[r - i + 2] * f[c - i + 1];
    }
    mem_free(f);
    return sum;
}
