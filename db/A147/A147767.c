/*
 * A147767  Triangle read by rows, square of A116598.
 * https://oeis.org/A147767
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, tabl
 * Formula:   a(r(r+1)/2 + c) = Sum_{j=0..m} d(j)*d(m-j) with m = r-c, d(0) =
 *            1, d(m) = p(m) - p(m-1) (p = A000041); A116598 is Toeplitz with
 *            T(r,c) = d(r-c), so its square is the self-convolution of d
 * Range:     u8 n <= 77, u16 n <= 77, u32 n <= 77, u64 n <= 77, u128 n <= 77,
 *            big any n
 * Validated: partial, pass, 78 terms through n = 77 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 0;
    while (((r + 1) * (r + 2)) / 2 <= n) ++r;
    idx_t c = n - (r * (r + 1)) / 2;
    idx_t m = r - c;

    seq_t *p = mem_new(seq_t, (size_t)(m + 1));
    seq_t *d = mem_new(seq_t, (size_t)(m + 1));
    p[0] = 1;
    for (idx_t i = 1; i <= m; ++i)
        for (idx_t j = i; j <= m; ++j)
            p[j] += p[j - i];
    d[0] = 1;
    for (idx_t i = 1; i <= m; ++i)
        d[i] = p[i] - p[i - 1];

    seq_t s = 0;
    for (idx_t j = 0; j <= m; ++j)
        s += d[j] * d[m - j];

    mem_free(p);
    mem_free(d);
    return s;
}
