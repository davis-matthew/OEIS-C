/*
 * A363912  Row sums of A363733.
 * https://oeis.org/A363912
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 1 + Sum_{i=1..n} Sum_{d|i} (n-i)^d, i.e. the sum of
 *            A363733(i,j) over i+j=n, where A(0,j)=1 and A(i,j)=Sum_{d|i} j^d
 *            for i>=1
 * Range:     u8 n <= 7, u16 n <= 11, u32 n <= 17, u64 n <= 26, u128 n <= 26,
 *            big any n
 * Validated: partial, pass, 27 terms through n = 26 (2026-11-21)
 * Helpers:   ipow
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/ipow.h"

static seq_t A363912_term(idx_t i, idx_t j)
{
    seq_t r = 0;
    for (idx_t d = 1; d <= i; ++d) {
        if (i % d == 0) {
            r += ipow((seq_t)j, (seq_t)d);
        }
    }
    return r;
}

seq_t a(idx_t n)
{
    seq_t sum = 1; /* i = 0 term */
    for (idx_t i = 1; i <= n; ++i) {
        sum += A363912_term(i, n - i);
    }
    return sum;
}
