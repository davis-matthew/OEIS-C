/*
 * A027325  a(n) = Sum_{k=0..n-2} T(n,k) * T(n,k+3), with T given by A026120.
 * https://oeis.org/A027325
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..n-2} T(n,k)*T(n,k+3), where row i of A026120
 *            has entries T(i,0..i+1): T(1,.)={1,1,0}; for i>=2: T(i,0)=1,
 *            T(i,1)=i-1, T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) (2<=j<=i),
 *            T(i,i+1)=T(i-1,i-1)+T(i-1,i). Rows are built by dynamic
 *            programming
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t len = N + 4;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    if (!prev || !cur) abort();

    /* row 1: 1,1,0 */
    prev[0] = (seq_t)1;
    prev[1] = (seq_t)1;
    prev[2] = (seq_t)0;

    for (size_t i = 2; i <= N; ++i) {
        cur[0] = (seq_t)1;
        cur[1] = (seq_t)(i - 1);
        for (size_t j = 2; j <= i; ++j)
            cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
        cur[i + 1] = prev[i - 1] + prev[i];
        seq_t *t = prev; prev = cur; cur = t;
    }

    seq_t s = (seq_t)0;
    for (size_t k = 0; k + 2 <= N; ++k)
        s += prev[k] * prev[k + 3];

    mem_free(prev);
    mem_free(cur);
    return s;
}
