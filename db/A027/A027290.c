/*
 * A027290  a(n) = Sum_{k=0..floor(n/2)-2} T(n,k) * T(n,k+3), with T given by
 *          A026009.
 * https://oeis.org/A027290
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)-2} T(n,k)*T(n,k+3), with T the
 *            triangle of A026009: T(n,0)=1; T(1,1)=1;
 *            T(n,k)=T(n-1,k-1)+T(n-1,k) for 1<=k<=floor((n+1)/2);
 *            T(n,n/2+1)=T(n-1,n/2) for even n
 * Range:     u8 n <= 7, u16 n <= 10, u32 n <= 18, u64 n <= 28, u128 n <= 28,
 *            big any n
 * Validated: partial, pass, 25 terms through n = 28 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

static idx_t A027290_row_len(idx_t n)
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
    idx_t prev_len = 1;
    seq_t *prev = mem_new(seq_t, prev_len);
    if (!prev)
        return 0;
    prev[0] = 1;

    for (idx_t i = 1; i <= n; ++i) {
        idx_t cur_len = A027290_row_len(i);
        seq_t *cur = mem_new(seq_t, cur_len);
        if (!cur) { mem_free(prev); return 0; }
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
        mem_free(prev);
        prev = cur;
        prev_len = cur_len;
    }

    seq_t sum = 0;
    idx_t top = n / 2;
    if (top >= 2) {
        for (idx_t k = 0; k + 2 <= top; ++k) {
            sum += prev[k] * prev[k + 3];
        }
    }
    mem_free(prev);
    return sum;
}
