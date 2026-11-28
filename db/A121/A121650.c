/*
 * A121650  A bisection of A121649; a(n) = A121649(2*n) = A121648(2*n)^(1/2).
 * https://oeis.org/A121650
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = c(2n), where c(0)=1 and c(k) = Sum_{m=0..floor((k-1)/2)}
 *            c(k-2m-1)*c(m)^2 (c = A121649)
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 18, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n * 2;
    seq_t *c = mem_new(seq_t, N + 1);
    if (c == NULL)
        abort();
    c[0] = (seq_t)1;
    for (size_t k = 1; k <= N; ++k) {
        seq_t acc = 0;
        size_t mmax = (k - 1) / 2;
        for (size_t m = 0; m <= mmax; ++m)
            acc += c[k - 2 * m - 1] * (c[m] * c[m]);
        c[k] = acc;
    }
    seq_t r = c[N];
    mem_free(c);
    return r;
}
