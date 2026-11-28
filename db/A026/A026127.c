/*
 * A026127  a(n) = T(2n-1,n-1), where T is the array in A026120.
 * https://oeis.org/A026127
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(2n-1,n-1) in A026120; rows built by T(i,0)=1,
 *            T(i,1)=i-1, T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j),
 *            T(i,i+1)=T(i-1,i-1)+T(i-1,i), rows 1: [1,1,0]; a(n)=entry n of
 *            row 2n-1 (0-based column)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 14, u64 n <= 20, u128 n <= 20,
 *            big any n
 * Validated: partial, pass, 20 terms through n = 20 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stddef.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t r = (size_t)(2 * n - 1);
    size_t cap = r + 3;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur = mem_new(seq_t, cap);
    if (!prev || !cur) abort();
    prev[0] = 1; prev[1] = 1; prev[2] = 0;
    size_t prev_len = 3;
    for (size_t i = 2; i <= r; ++i) {
        cur[0] = 1;
        cur[1] = (seq_t)(i - 1);
        for (size_t j = 2; j <= i; ++j) {
            seq_t s = prev[j - 2] + prev[j - 1];
            if (j < prev_len) s += prev[j];
            cur[j] = s;
        }
        cur[i + 1] = prev[i - 1] + prev[i];
        seq_t *t = prev; prev = cur; cur = t;
        prev_len = i + 2;
    }
    seq_t res = prev[(size_t)n];
    mem_free(prev);
    mem_free(cur);
    return res;
}
