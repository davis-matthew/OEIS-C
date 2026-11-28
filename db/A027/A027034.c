/*
 * A027034  a(n) = T(n,2n-10), T given by A027023.
 * https://oeis.org/A027034
 *
 * Offset:    5    (a(5) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,2n-10), where T is the Tribonacci array A027023:
 *            T(n,0)=T(n,1)=T(n,2n)=1 for n>=1, T(n,2)=1 for n>=2, T(0,0)=1,
 *            T(n,k)=T(n-1,k-3)+T(n-1,k-2)+T(n-1,k-1) for 3<=k<=2n-1
 * Range:     u8 n <= 10, u16 n <= 14, u32 n <= 24, u64 n <= 44, u128 n <= 84,
 *            big any n
 * Validated: full, pass, 746 terms through n = 750 (2026-11-26)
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
    seq_t *prev = mem_new(seq_t, 2 * N + 3);
    seq_t *cur  = mem_new(seq_t, 2 * N + 3);
    prev[0] = (seq_t)1;                      /* row 0 */
    for (size_t i = 1; i <= N; ++i) {
        size_t len = 2 * i + 1;
        cur[0] = (seq_t)1;
        cur[1] = (seq_t)1;
        cur[len - 1] = (seq_t)1;
        if (i >= 2) {
            cur[2] = (seq_t)1;
            for (size_t k = 3; k + 2 <= len; ++k)
                cur[k] = prev[k - 3] + prev[k - 2] + prev[k - 1];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[2 * N - 10];
    mem_free(prev);
    mem_free(cur);
    return res;
}
