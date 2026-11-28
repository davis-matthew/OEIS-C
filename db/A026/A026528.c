/*
 * A026528  a(n) = T(2*n-1, n-1), T given by A026519.
 * https://oeis.org/A026528
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026519(2*n-1, n-1); T(0,0)=1, T(m,0)=T(m,2m)=1,
 *            T(m,1)=T(m,2m-1)=floor((m+1)/2), T(m,k)=T(m-1,k-2)+T(m-1,k) for
 *            m even, T(m,k)=T(m-1,k-2)+T(m-1,k-1)+T(m-1,k) for m odd
 * Range:     u8 n <= 5, u16 n <= 9, u32 n <= 17, u64 n <= 32, u128 n <= 62,
 *            big any n
 * Validated: full, pass, 1000 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t R = (size_t)(2 * n - 1);
    size_t K = (size_t)(n - 1);
    size_t maxlen = 2 * R + 1;
    seq_t *prev = mem_new(seq_t, maxlen);
    seq_t *curr = mem_new(seq_t, maxlen);
    prev[0] = (seq_t)1;
    for (size_t i = 1; i <= R; ++i) {
        size_t len = 2 * i + 1;
        curr[0] = (seq_t)1;
        curr[len - 1] = (seq_t)1;
        seq_t mid = (seq_t)((i + 1) / 2);
        curr[1] = mid;
        curr[len - 2] = mid;
        for (size_t j = 2; j + 2 < len; ++j) {
            if ((i & 1) == 0) curr[j] = prev[j - 2] + prev[j];
            else curr[j] = prev[j - 2] + prev[j - 1] + prev[j];
        }
        seq_t *t = prev; prev = curr; curr = t;
    }
    seq_t result = prev[K];
    mem_free(prev);
    mem_free(curr);
    return result;
}
