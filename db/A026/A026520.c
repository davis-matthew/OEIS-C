/*
 * A026520  a(n) = T(n,n), T given by A026519. Also a(n) = number of integer
 *          strings s(0), ..., s(n), counted by T, such that s(n) = 0.
 * https://oeis.org/A026520
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026519(n, n), where T(n,k) = T(n-1,k-2) + T(n-1,k) for n
 *            even, T(n,k) = T(n-1,k-2) + T(n-1,k-1) + T(n-1,k) for n odd,
 *            T(n,0) = T(n,2n) = 1, T(n,1) = T(n,2n-1) = floor((n+1)/2),
 *            T(0,0) = 1
 * Range:     u8 n <= 8, u16 n <= 14, u32 n <= 27, u64 n <= 52, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n == 0) return (seq_t)1;
    size_t maxlen = (size_t)(2 * n + 1);
    seq_t *prev = mem_new(seq_t, maxlen + 1);
    seq_t *curr = mem_new(seq_t, maxlen + 1);
    prev[0] = (seq_t)1;
    for (size_t i = 1; i <= (size_t)n; ++i) {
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
    seq_t result = prev[(size_t)n];
    mem_free(prev);
    mem_free(curr);
    return result;
}
