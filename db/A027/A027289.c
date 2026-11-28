/*
 * A027289  a(n) = Sum_{k=0..floor(n/2)-1} T(n,k) * T(n,k+2), with T given by
 *          A026009.
 * https://oeis.org/A027289
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)-1} T(n,k)*T(n,k+2), T = A026009
 *            triangle (rows built by recurrence T(n,0)=1, T(1,1)=1,
 *            T(n,k)=T(n-1,k-1)+T(n-1,k), T(n,n/2+1)=T(n-1,n/2) for even n)
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 18, u64 n <= 27, u128 n <= 27,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 27 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t size = n / 2 + 3;
    seq_t *prev = mem_new(seq_t, size);
    seq_t *cur = mem_new(seq_t, size);
    if (!prev || !cur) {
        if (prev) mem_free(prev);
        if (cur) mem_free(cur);
        return 0;
    }
    prev[0] = 1; /* row 0 */
    idx_t prevmax = 0;
    for (idx_t i = 1; i <= n; ++i) {
        idx_t curmax = i / 2 + 1;
        for (idx_t j = 0; j < size; ++j) cur[j] = 0;
        cur[0] = 1;
        for (idx_t j = 1; j <= curmax; ++j) {
            if ((i & 1) == 0 && j == i / 2 + 1) {
                cur[j] = prev[i / 2];
            } else {
                seq_t x = prev[j - 1];
                if (j <= prevmax) x += prev[j];
                cur[j] = x;
            }
        }
        seq_t *t = prev; prev = cur; cur = t;
        prevmax = curmax;
    }
    seq_t sum = 0;
    for (idx_t k = 0; k + 1 <= n / 2; ++k)
        sum += prev[k] * prev[k + 2];
    mem_free(prev);
    mem_free(cur);
    return sum;
}
