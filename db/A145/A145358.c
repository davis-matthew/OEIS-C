/*
 * A145358  Row sums of triangle A145357 and of array A145356.
 * https://oeis.org/A145358
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{m=1..n} A145357(n,m) = [x^n] Product_{j>=1} 1/(1 -
 *            w(j)*x^j), w(j) = (j+4)!/120, w(1)=1, w(j)=w(j-1)*(j+4)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 18, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    size_t N = (size_t)n;
    seq_t *f = mem_new(seq_t, N + 1);
    f[0] = (seq_t)1;
    seq_t w = (seq_t)1;
    for (size_t j = 1; j <= N; ++j) {
        if (j > 1) w = w * (seq_t)(j + 4);
        for (size_t s = j; s <= N; ++s)
            f[s] += f[s - j] * w;
    }
    seq_t r = f[N];
    mem_free(f);
    return r;
}
