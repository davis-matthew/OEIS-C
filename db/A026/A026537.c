/*
 * A026537  a(n) = T(n,n), T given by A026536. Also a(n) = number of integer
 *          strings s(0), ..., s(n), counted by T, such that s(n)=0.
 * https://oeis.org/A026537
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n) where T is A026536: T(i,0)=T(i,2i)=1,
 *            T(i,1)=T(i,2i-1)=floor(i/2); for j=2..2i-2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) for even i,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j) for odd i
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 27, u64 n <= 52, u128 n <= 102,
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
    idx_t len = 2 * n + 1;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);

    for (idx_t i = 0; i <= n; ++i) {
        cur[0] = (seq_t)1;
        cur[2 * i] = (seq_t)1;
        if (i >= 1) {
            seq_t half = (seq_t)(i / 2);
            cur[1] = half;
            cur[2 * i - 1] = half;
        }
        if (i >= 2) {
            if ((i & 1) == 0) {
                for (idx_t j = 2; j <= 2 * i - 2; ++j)
                    cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
            } else {
                for (idx_t j = 2; j <= 2 * i - 2; ++j)
                    cur[j] = prev[j - 2] + prev[j];
            }
        }
        if (i == n) break;
        seq_t *t = prev;
        prev = cur;
        cur = t;
    }

    seq_t result = cur[n];
    mem_free(prev);
    mem_free(cur);
    return result;
}
