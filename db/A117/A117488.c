/*
 * A117488  The number 1 followed by 2*k+1 terms from column k of table
 *          A115994.
 * https://oeis.org/A117488
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  tabf, nonn
 * Formula:   row r of the triangle (r>=1) has 2r-1 terms; with k=r-1 and
 *            j=0..2k, the term is T(k^2+j,k) = Sum_{i=0..j} q(i)*q(j-i),
 *            where q(i) = number of partitions of i into parts <= k (A115994
 *            Durfee-square counts). The row index is r = ceil(sqrt(n))
 * Range:     u8 n <= 34, u16 n <= 71, u32 n <= 71, u64 n <= 71, u128 n <= 71,
 *            big any n
 * Validated: partial, pass, 71 terms through n = 71 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t r = 1;
    while (r * r < n) r++;
    idx_t k = r - 1;
    idx_t j = n - k * k - 1;

    seq_t *q = mem_new(seq_t, (size_t)(j + 1));
    q[0] = 1;
    for (idx_t p = 1; p <= k; p++)
        for (idx_t i = p; i <= j; i++)
            q[i] += q[i - p];

    seq_t s = 0;
    for (idx_t i = 0; i <= j; i++)
        s += q[i] * q[j - i];

    mem_free(q);
    return s;
}
