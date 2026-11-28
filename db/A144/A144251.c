/*
 * A144251  Eigensequence of triangle A054142.
 * https://oeis.org/A144251
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-1} binomial(2*(n-1)-k, k)*a(k) for n>0, a(0)
 *            = 1
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 12, u64 n <= 19, u128 n <= 31,
 *            big any n
 * Validated: full, pass, 377 terms through n = 376 (2026-11-26)
 * Helpers:   binomial, mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/binomial.h"
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    static seq_t *memo = NULL;
    static size_t cap = 0;
    static size_t have = 0; /* terms 0..have-1 are computed */

    if ((size_t)n >= cap) {
        size_t new_cap = (cap == 0) ? 16 : cap * 2;
        while ((size_t)n >= new_cap)
            new_cap *= 2;
        memo = mem_resize(seq_t, memo, new_cap);
        for (size_t i = cap; i < new_cap; ++i)
            memo[i] = 0;
        cap = new_cap;
    }

    while (have <= (size_t)n) {
        size_t i = have;
        if (i == 0) {
            memo[0] = 1;
        } else {
            seq_t sum = 0;
            for (size_t k = 0; k < i; ++k) {
                seq_t c = binomial((idx_t)(2 * (i - 1) - k), (idx_t)k);
                sum += c * memo[k];
            }
            memo[i] = sum;
        }
        have++;
    }
    return memo[n];
}
