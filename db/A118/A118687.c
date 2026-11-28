/*
 * A118687  A triangular array made from polynomial coefficients of A049614.
 * https://oeis.org/A118687
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  sign, tabl, less
 * Formula:   T(n,k) = [x^k] Product_{j=0..n-1} (1 - A049614(j)*x), T(0,0)=1;
 *            a(m) = T(r,c) with m = r(r+1)/2 + c
 * Range:     i8 n <= 24, i16 n <= 39, i32 n <= 59, i64 n <= 95, i128 n <= 143,
 *            big any n
 * Validated: full, pass, 1378 terms through n = 1377 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

static int A118687_composite(idx_t k)
{
    if (k < 4) return 0;
    for (idx_t d = 2; d * d <= k; ++d)
        if (k % d == 0) return 1;
    return 0;
}

seq_t a(idx_t n)
{
    idx_t r = 0;
    while ((r + 1) * (r + 2) / 2 <= n) ++r;
    idx_t c = n - r * (r + 1) / 2;

    if (r == 0) return (seq_t)1;

    seq_t *p = mem_new(seq_t, (size_t)r + 1);
    p[0] = (seq_t)1;
    seq_t A = (seq_t)1; /* A049614(k) */
    for (idx_t k = 0; k < r; ++k) {
        if (k > 0 && A118687_composite(k)) A = A * (seq_t)k;
        for (idx_t j = k + 1; j >= 1; --j)
            p[j] = p[j] - A * p[j - 1];
    }
    seq_t res = p[c];
    mem_free(p);
    return res;
}
