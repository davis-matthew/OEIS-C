/*
 * A145359  Second column (m=2) of triangle A145357 (S1hat(6)).
 * https://oeis.org/A145359
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = Sum_{i=1..floor((n+1)/2)} w(i)*w(n+1-i), with w(j) =
 *            (j+4)!/120, i.e. w(1)=1, w(j)=w(j-1)*(j+4); this is the sum over
 *            partitions of n+1 into exactly 2 parts, A145357(n+2,2)
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 10, u64 n <= 18, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t s = n + 1;
    seq_t *w = mem_new(seq_t, (size_t)s + 1);
    w[1] = (seq_t)1;
    for (idx_t j = 2; j < s; ++j)
        w[j] = w[j - 1] * (seq_t)(j + 4);
    seq_t sum = (seq_t)0;
    for (idx_t i = 1; i <= s / 2; ++i)
        sum += w[i] * w[s - i];
    mem_free(w);
    return sum;
}
