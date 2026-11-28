/*
 * A027287  Self-convolution of array T given by A026009.
 * https://oeis.org/A027287
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i+j=L} T(n,i)*T(n,j), the coefficient of x^L in (row
 *            n of A026009)^2, where L is the last column index of row n.
 *            Rows: T(n,0)=1, T(1,1)=1, T(n,k)=T(n-1,k-1)+T(n-1,k) for
 *            1<=k<=[(n+1)/2], and T(n,n/2+1)=T(n-1,n/2) for even n; a(0)=1
 * Range:     u8 n <= 5, u16 n <= 10, u32 n <= 21, u64 n <= 25, u128 n <= 25,
 *            big any n
 * Validated: partial, pass, 26 terms through n = 25 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static idx_t A027287_row_len(idx_t n)
{
    if (n == 0)
        return 1;
    idx_t len = (n + 1) / 2 + 1;
    if ((n & 1) == 0)
        len += 1;
    return len;
}

seq_t a(idx_t n)
{
    idx_t cap = n / 2 + 4;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur = mem_new(seq_t, cap);
    if (!prev || !cur) {
        if (prev) mem_free(prev);
        if (cur) mem_free(cur);
        return 0;
    }
    idx_t prev_len = 1;
    prev[0] = 1;
    for (idx_t i = 1; i <= n; ++i) {
        idx_t cur_len = A027287_row_len(i);
        cur[0] = 1;
        for (idx_t j = 1; j < cur_len; ++j) {
            if ((i & 1) == 0 && j == i / 2 + 1) {
                cur[j] = prev[i / 2];
            } else {
                seq_t x = prev[j - 1];
                seq_t y = (j < prev_len) ? prev[j] : (seq_t)0;
                cur[j] = x + y;
            }
        }
        seq_t *t = prev; prev = cur; cur = t;
        prev_len = cur_len;
    }
    idx_t L = prev_len - 1;
    seq_t sum = 0;
    for (idx_t i = 0; i <= L; ++i)
        sum += prev[i] * prev[L - i];
    mem_free(prev);
    mem_free(cur);
    return sum;
}
