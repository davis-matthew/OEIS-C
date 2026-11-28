/*
 * A027043  a(n) = Sum_{k=0..2n} (k+1) * A027023(n,k).
 * https://oeis.org/A027043
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n} (k+1)*T(n,k), T = A027023 (Tribonacci
 *            array: T(n,0)=T(n,1)=T(n,2n)=1, T(n,2)=1 for n>=2,
 *            T(n,k)=T(n-1,k-3)+T(n-1,k-2)+T(n-1,k-1) for 3<=k<=2n-1)
 * Range:     u8 n <= 3, u16 n <= 8, u32 n <= 18, u64 n <= 37, u128 n <= 77,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t cap = 2 * N + 1;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur = mem_new(seq_t, cap);
    for (size_t i = 0; i <= N; ++i) {
        size_t len = 2 * i + 1;
        for (size_t k = 0; k < len; ++k) cur[k] = (seq_t)0;
        cur[0] = (seq_t)1;
        if (i >= 1) {
            cur[1] = (seq_t)1;
            cur[len - 1] = (seq_t)1;
        }
        if (i >= 2) {
            cur[2] = (seq_t)1;
            for (size_t k = 3; k + 2 <= len; ++k)
                cur[k] = prev[k - 3] + prev[k - 2] + prev[k - 1];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t sum = (seq_t)0;
    for (size_t k = 0; k <= 2 * N; ++k)
        sum += (seq_t)(k + 1) * prev[k];
    mem_free(prev);
    mem_free(cur);
    return sum;
}
