/*
 * A124527  Row sums of triangle A124526.
 * https://oeis.org/A124527
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..floor(n/2)}
 *            A049020(floor(n/2),k)*A049020(ceil(n/2),k), where
 *            A049020(0,0)=1, A(m,k) = (k+1)*A(m-1,k) + A(m-1,k-1) +
 *            (k+1)*A(m-1,k+1)
 * Range:     u8 n <= 6, u16 n <= 10, u32 n <= 16, u64 n <= 27, u128 n <= 46,
 *            big any n
 * Validated: full, pass, 501 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t n0 = (size_t)(n / 2);
    size_t n1 = (size_t)((n + 1) / 2);
    seq_t *prev = mem_new(seq_t, n1 + 2);
    seq_t *cur = mem_new(seq_t, n1 + 2);
    seq_t *saved = mem_new(seq_t, n0 + 2);
    seq_t result = 0;

    cur[0] = 1;
    if (n0 == 0) saved[0] = 1;
    for (size_t m = 1; m <= n1; ++m) {
        seq_t *t = prev; prev = cur; cur = t;
        for (size_t k = 0; k <= m; ++k) {
            seq_t term = (seq_t)(k + 1) * prev[k] + (seq_t)(k + 1) * prev[k + 1];
            if (k > 0) term += prev[k - 1];
            cur[k] = term;
        }
        cur[m + 1] = 0;
        if (m == n0) {
            for (size_t k = 0; k <= m; ++k) saved[k] = cur[k];
        }
    }
    for (size_t k = 0; k <= n0; ++k) result += saved[k] * cur[k];

    mem_free(prev);
    mem_free(cur);
    mem_free(saved);
    return result;
}
