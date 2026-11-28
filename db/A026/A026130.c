/*
 * A026130  T(4n,n), where T is the array in A026120.
 * https://oeis.org/A026130
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(4n,n), where T(i,0) = 1, T(1,1) = 1, T(1,2) = 0, T(i,1)
 *            = i-1 and T(i,j) = T(i-1,j-2) + T(i-1,j-1) + T(i-1,j) for 2 <= j
 *            <= i+1 (with T(i-1,i+1) = 0) for i >= 2; a(0) = T(0,0) = 1
 * Range:     u8 n <= 2, u16 n <= 5, u32 n <= 9, u64 n <= 19, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 21 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0)
        return (seq_t)1;
    size_t w = (size_t)n + 1;          /* columns 0..n are all that is needed */
    size_t rows = 4 * (size_t)n;
    seq_t *cur = mem_new(seq_t, w + 2);
    if (!cur)
        abort();
    /* row 1: 1, 1, 0 (zero-initialized beyond) */
    cur[0] = (seq_t)1;
    cur[1] = (seq_t)1;
    for (size_t i = 2; i <= rows; ++i) {
        size_t jmax = i + 1;           /* row i has entries j = 0..i+1 */
        if (jmax > w - 1)
            jmax = w - 1;
        for (size_t j = jmax; j >= 2; --j)
            cur[j] = cur[j - 2] + cur[j - 1] + cur[j];
        cur[1] = (seq_t)(i - 1);
        cur[0] = (seq_t)1;
    }
    seq_t r = cur[(size_t)n];
    mem_free(cur);
    return r;
}
