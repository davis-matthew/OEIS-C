/*
 * A056200  a(n) = 2^n - A056045(n).
 * https://oeis.org/A056200
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 2^n - A056045(n), where A056045(n) = Sum_{d|n}
 *            binomial(n,d)
 * Range:     u8 n <= 8, u16 n <= 16, u32 n <= 32, u64 n <= 64, u128 n <= 128,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   binomial
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/binomial.h"

static seq_t A056045_a(idx_t n)
{
    if (n == 0)
        return 0;
    seq_t sum = 0;
    for (idx_t i = 1; i <= n / i; ++i)
    {
        if (n % i == 0)
        {
            sum += binomial(n, i);
            idx_t j = n / i;
            if (j != i)
                sum += binomial(n, j);
        }
    }
    return sum;
}

seq_t a(idx_t n)
{
    seq_t p = 1;
    for (idx_t i = 0; i < n; ++i)
        p = p + p;
    return p - A056045_a(n);
}
