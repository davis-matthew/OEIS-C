/*
 * A027045  a(n) = Sum_{k=n+1..2*n} T(n, k), T given by A027023.
 * https://oeis.org/A027045
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=n+1..2n} T(n,k), where T is the Tribonacci array
 *            A027023: T(i,0)=1, T(i,1)=T(i,2i)=1 (i>=1), T(i,2)=1 (i>=2),
 *            T(i,k)=T(i-1,k-3)+T(i-1,k-2)+T(i-1,k-1) for 3<=k<=2i-1
 * Range:     u8 n <= 5, u16 n <= 11, u32 n <= 21, u64 n <= 41, u128 n <= 82,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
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
    size_t cap = 2 * N + 1;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur = mem_new(seq_t, cap);
    prev[0] = (seq_t)1;                 /* row 0 */
    for (size_t i = 1; i <= N; ++i) {
        size_t len = 2 * i + 1;
        for (size_t k = 0; k < len; ++k) cur[k] = (seq_t)0;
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
    seq_t s = (seq_t)0;
    for (size_t k = N + 1; k <= 2 * N; ++k) s += prev[k];
    mem_free(prev);
    mem_free(cur);
    return s;
}
