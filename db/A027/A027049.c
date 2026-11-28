/*
 * A027049  a(n) = Sum_{k=0..2n-3} T(n,k) * T(n,k+3), with T given by A027023.
 * https://oeis.org/A027049
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-3} T(n,k)*T(n,k+3), T = A027023
 *            (T(n,0)=T(n,1)=1, T(n,2)=1 for n>=2, T(n,2n)=1,
 *            T(n,k)=T(n-1,k-3)+T(n-1,k-2)+T(n-1,k-1) for 3<=k<=2n-1)
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 12, u64 n <= 22, u128 n <= 43,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    seq_t *prev = mem_new(seq_t, 2 * N + 3);
    seq_t *cur = mem_new(seq_t, 2 * N + 3);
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
    /* prev now holds row N */
    seq_t s = (seq_t)0;
    if (N >= 2) {
        for (size_t k = 0; k + 3 <= 2 * N; ++k)
            s += prev[k] * prev[k + 3];
    }
    mem_free(prev);
    mem_free(cur);
    return s;
}
