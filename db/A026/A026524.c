/*
 * A026524  a(n) = T(n, n-4), T given by A026519. Also a(n) = number of
 *          integer strings s(0), ..., s(n), counted by T, such that s(n) = 4.
 * https://oeis.org/A026524
 *
 * Offset:    4    (a(4) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A026519(n, n-4), where T(0,0) = 1 and, for n >= 1, T(n,0)
 *            = T(n,2n) = 1, T(n,1) = T(n,2n-1) = floor((n+1)/2), and for the
 *            other k T(n,k) = T(n-1,k-2) + T(n-1,k) if n is even, or
 *            T(n-1,k-2) + T(n-1,k-1) + T(n-1,k) if n is odd
 * Range:     u8 n <= 9, u16 n <= 15, u32 n <= 27, u64 n <= 52, u128 n <= 102,
 *            big any n
 * Validated: full, pass, 997 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    if (n < 4) return (seq_t)0;
    size_t N = (size_t)n;
    size_t maxlen = 2 * N + 1;
    seq_t *prev = mem_new(seq_t, maxlen);
    seq_t *curr = mem_new(seq_t, maxlen);
    if (!prev || !curr) {
        mem_free(prev);
        mem_free(curr);
        return (seq_t)0;
    }
    prev[0] = (seq_t)1;
    for (size_t i = 1; i <= N; ++i) {
        size_t len = 2 * i + 1;
        for (size_t j = 2; j + 2 < len; ++j) {
            if ((i & 1) == 0) {
                curr[j] = prev[j - 2] + prev[j];
            } else {
                curr[j] = prev[j - 2] + prev[j - 1] + prev[j];
            }
        }
        seq_t mid = (seq_t)((i + 1) / 2);
        curr[0] = (seq_t)1;
        curr[len - 1] = (seq_t)1;
        curr[1] = mid;
        curr[len - 2] = mid;
        seq_t *tmp = prev;
        prev = curr;
        curr = tmp;
    }
    seq_t result = prev[N - 4];
    mem_free(prev);
    mem_free(curr);
    return result;
}
