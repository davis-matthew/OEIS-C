/*
 * A026538  a(n) = T(n,n-1), T given by A026536. Also a(n) = number of integer
 *          strings s(0), ..., s(n), counted by T, such that s(n) = 1.
 * https://oeis.org/A026538
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = T(n,n-1) where T is A026536: T(i,0)=T(i,2i)=1,
 *            T(i,1)=T(i,2i-1)=floor(i/2) (i>=1),
 *            T(i,j)=T(i-1,j-2)+T(i-1,j-1)+T(i-1,j) for even i>=2,
 *            T(i,j)=T(i-1,j-2)+T(i-1,j) for odd i>=3, j=2..2i-2
 * Range:     u8 n <= 8, u16 n <= 15, u32 n <= 27, u64 n <= 52, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n < 1) return (seq_t)0;
    idx_t len = 2 * n + 1;
    seq_t *prev = mem_new(seq_t, len);
    seq_t *cur = mem_new(seq_t, len);
    prev[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; ++i) {
        for (idx_t j = 0; j <= 2 * i; ++j) cur[j] = (seq_t)0;
        cur[0] = (seq_t)1;
        cur[2 * i] = (seq_t)1;
        seq_t half = (seq_t)(i / 2);
        cur[1] = half;
        cur[2 * i - 1] = half;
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
    seq_t result = prev[n - 1];
    mem_free(prev);
    mem_free(cur);
    return result;
}
