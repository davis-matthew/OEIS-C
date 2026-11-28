/*
 * A059420  A diagonal of A059419.
 * https://oeis.org/A059420
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn, easy
 * Formula:   a(n) = A059419(2*n+3, 3), where T(r,k) is the coefficient of
 *            x^r/r! in tan(x)^k/k!; T(1,1)=1, T(r,r)=1, T(r+1,k) = T(r,k-1) +
 *            k*(k+1)*T(r,k+1)
 * Range:     u8 n <= 1, u16 n <= 3, u32 n <= 5, u64 n <= 9, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t R = 2 * n + 3;
    seq_t *prev = mem_new(seq_t, R + 3);
    seq_t *cur = mem_new(seq_t, R + 3);
    prev[1] = (seq_t)1;
    for (idx_t row = 2; row <= R; ++row) {
        for (idx_t col = 1; col <= row; ++col) {
            if (col == row) {
                cur[col] = (seq_t)1;
            } else {
                cur[col] = prev[col - 1] + (seq_t)col * (seq_t)(col + 1) * prev[col + 1];
            }
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t res = prev[3];
    mem_free(prev);
    mem_free(cur);
    return res;
}
