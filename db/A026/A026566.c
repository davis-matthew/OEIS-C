/*
 * A026566  a(n) = Sum{T(i,j)}, 0<=j<=i, 0<=i<=n, T given by A026552.
 * https://oeis.org/A026566
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{i=0..n} Sum_{j=0..i} A026552(i,j); rows T(i,.) built
 *            by the A026552 recurrence (only columns 0..n kept)
 * Range:     u8 n <= 5, u16 n <= 12, u32 n <= 24, u64 n <= 49, u128 n <= 98,
 *            big any n
 * Validated: full, pass, 1001 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    size_t N = (size_t)n;
    size_t W = N + 1;
    seq_t *prev = mem_new(seq_t, W);
    seq_t *cur  = mem_new(seq_t, W);
    seq_t total = (seq_t)1;           /* row 0: T(0,0) = 1 */
    if (N == 0) {
        mem_free(prev);
        mem_free(cur);
        return total;
    }
    /* row 1 = 1,1,1 */
    for (size_t i = 0; i < W && i < 3; ++i) prev[i] = (seq_t)1;
    total += prev[0] + prev[1];
    for (size_t r = 2; r <= N; ++r) {
        size_t len = 2 * r + 1;
        for (size_t i = 0; i < W; ++i) {
            seq_t v = (seq_t)0;
            if (i < len) {
                if (i == 0 || i == len - 1) {
                    v = (seq_t)1;
                } else if ((r & 1) == 0 && (i == 1 || i == len - 2)) {
                    v = (seq_t)(r / 2 + 1);
                } else if ((r & 1) == 0) {
                    if (i >= 2) v += prev[i - 2];
                    v += prev[i - 1];
                    v += prev[i];
                } else {
                    if (i >= 2) v += prev[i - 2];
                    v += prev[i];
                }
            }
            cur[i] = v;
        }
        for (size_t i = 0; i <= r; ++i) total += cur[i];
        seq_t *t = prev; prev = cur; cur = t;
    }
    mem_free(prev);
    mem_free(cur);
    return total;
}
