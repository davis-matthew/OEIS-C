/*
 * A026540  a(n) = T(n,n-3), T given by A026536. Also number of integer
 *          strings s(0), ..., s(n), counted by T, such that s(n) = 3.
 * https://oeis.org/A026540
 *
 * Offset:    3    (a(3) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-3), T = A026536: T(i,0)=T(i,2i)=1;
 *            T(i,1)=T(i,2i-1)=floor(i/2); for j=2..2i-2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) (i even),
 *            T(i,j)=T(i-1,j-2)+T(i-1,j) (i odd)
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 27, u64 n <= 53, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 998 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 3) return (seq_t)0;
    idx_t len = 2 * n + 1;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    idx_t col = n - 3;
    seq_t result = (seq_t)0;

    for (idx_t i = 0; i <= n; ++i) {
        idx_t top = 2 * i;
        cur[0] = (seq_t)1;
        cur[top] = (seq_t)1;
        if (i >= 1) {
            seq_t half = (seq_t)(i / 2);
            cur[1] = half;
            cur[top - 1] = half;
        }
        if (i >= 2) {
            if ((i & 1) == 0) {
                for (idx_t j = 2; j + 2 <= top; ++j)
                    cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
            } else {
                for (idx_t j = 2; j + 2 <= top; ++j)
                    cur[j] = prev[j - 2] + prev[j];
            }
        }
        if (i == n) {
            result = cur[col];
            break;
        }
        seq_t *t = prev;
        prev = cur;
        cur = t;
    }

    mem_free(prev);
    mem_free(cur);
    return result;
}
