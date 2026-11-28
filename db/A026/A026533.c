/*
 * A026533  a(n) = Sum_{i=0..n} Sum_{j=0..i} T(i,j), T given by A026519.
 * https://oeis.org/A026533
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} Sum_{j=0..i} T(i,j), T = A026519: T(0,0)=1;
 *            T(i,0)=T(i,2i)=1, T(i,1)=T(i,2i-1)=floor((i+1)/2); interior
 *            T(i,k)=T(i-1,k-2)+T(i-1,k) for i even,
 *            T(i-1,k-2)+T(i-1,k-1)+T(i-1,k) for i odd
 * Range:     u8 n <= 6, u16 n <= 12, u32 n <= 24, u64 n <= 49, u128 n <= 99,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t maxlen = (size_t)(2 * n + 1);
    seq_t *prev = mem_new(seq_t, maxlen);
    seq_t *curr = mem_new(seq_t, maxlen);
    seq_t total = (seq_t)1;
    prev[0] = (seq_t)1;
    for (idx_t i = 1; i <= n; ++i) {
        size_t len = (size_t)(2 * i + 1);
        curr[0] = (seq_t)1;
        curr[len - 1] = (seq_t)1;
        seq_t mid = (seq_t)((i + 1) / 2);
        curr[1] = mid;
        curr[len - 2] = mid;
        for (size_t j = 2; j + 2 < len; ++j) {
            if ((i & 1) == 0) curr[j] = prev[j - 2] + prev[j];
            else curr[j] = prev[j - 2] + prev[j - 1] + prev[j];
        }
        for (size_t j = 0; j <= (size_t)i; ++j) total += curr[j];
        seq_t *t = prev; prev = curr; curr = t;
    }
    mem_free(prev);
    mem_free(curr);
    return total;
}
