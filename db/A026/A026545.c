/*
 * A026545  a(n) = T(2n-1, n-1), T given by A026536.
 * https://oeis.org/A026545
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026536(2*n-1, n-1), where T(i,0)=T(i,2i)=1,
 *            T(i,1)=T(i,2i-1)=floor(i/2),
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) for even i,
 *            T(i-1,j-2)+T(i-1,j) for odd i (j=2..2i-2)
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 32, u128 n <= 63,
 *            big any n
 * Validated: full, pass, 300 terms through n = 300 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t row = 2 * n - 1;
    idx_t col = n - 1;
    idx_t len = 2 * row + 1;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    for (idx_t i = 0; i <= row; ++i) {
        for (idx_t j = 0; j <= 2 * i; ++j) cur[j] = (seq_t)0;
        cur[0] = (seq_t)1;
        cur[2 * i] = (seq_t)1;
        if (i >= 1) {
            seq_t h = (seq_t)(i / 2);
            cur[1] = h;
            cur[2 * i - 1] = h;
        }
        if (i >= 2) {
            if ((i & 1) == 0) {
                for (idx_t j = 2; j + 2 <= 2 * i; ++j)
                    cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
            } else {
                for (idx_t j = 2; j + 2 <= 2 * i; ++j)
                    cur[j] = prev[j - 2] + prev[j];
            }
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t result = prev[col];
    mem_free(prev);
    mem_free(cur);
    return result;
}
