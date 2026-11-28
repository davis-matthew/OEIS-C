/*
 * A027046  a(n) = Sum_{k=0..n} T(n,k) * T(n,n+k), with T given by A027023.
 * https://oeis.org/A027046
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n} T(n,k)*T(n,n+k), with T the Tribonacci array
 *            A027023: T(i,0)=T(i,1)=T(i,2i)=1 (i>=1), T(i,2)=1 (i>=2),
 *            T(0,0)=1, T(i,k) = T(i-1,k-3)+T(i-1,k-2)+T(i-1,k-1) for 3 <= k
 *            <= 2i-1
 * Range:     u8 n <= 4, u16 n <= 8, u32 n <= 15, u64 n <= 28, u128 n <= 55,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t width = 2 * N + 1;
    seq_t *prev = mem_new(seq_t, width);
    seq_t *cur = mem_new(seq_t, width);
    prev[0] = 1;                      /* row 0 */
    for (size_t i = 1; i <= N; ++i) {
        size_t len = 2 * i + 1;
        cur[0] = 1;
        cur[1] = 1;
        cur[len - 1] = 1;
        if (i >= 2) cur[2] = 1;
        if (i >= 2) {
            for (size_t k = 3; k + 2 <= len; ++k)
                cur[k] = prev[k - 3] + prev[k - 2] + prev[k - 1];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t sum = 0;
    for (size_t k = 0; k <= N; ++k)
        sum += prev[k] * prev[N + k];
    mem_free(prev);
    mem_free(cur);
    return sum;
}
