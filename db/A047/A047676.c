/*
 * A047676  Main diagonal of square array defined in A047675.
 * https://oeis.org/A047676
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A047675(n+1,n+1), where A047675(i,1)=i, A047675(1,k)=k,
 *            A047675(i,k)=A047675(i-1,k-1)*A047675(i-1,k)*A047675(i,k-1).
 *            Computed by row-by-row DP
 * Range:     u8 n <= 1, u16 n <= 2, u32 n <= 2, u64 n <= 3, u128 n <= 3,
 *            big any n
 * Validated: partial, pass, 5 terms through n = 4 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t m = n + 1;
    seq_t *prev = mem_new(seq_t, (size_t)m + 2);
    seq_t *cur  = mem_new(seq_t, (size_t)m + 2);
    for (idx_t j = 1; j <= m; ++j) cur[j] = (seq_t)j;
    for (idx_t i = 2; i <= m; ++i) {
        seq_t *t = prev; prev = cur; cur = t;
        cur[1] = (seq_t)i;
        for (idx_t j = 2; j <= m; ++j)
            cur[j] = prev[j - 1] * prev[j] * cur[j - 1];
    }
    seq_t r = cur[m];
    mem_free(prev);
    mem_free(cur);
    return r;
}
