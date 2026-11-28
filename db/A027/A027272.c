/*
 * A027272  Self-convolution of row n of array T given by A026552.
 * https://oeis.org/A027272
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2*n} T(n,k)*T(n,2*n-k), T = A026552 (row n has
 *            2n+1 terms; computed by row recurrence of A026552)
 * Range:     u8 n <= 3, u16 n <= 7, u32 n <= 13, u64 n <= 25, u128 n <= 51,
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
    size_t cap = 2 * N + 3;
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur  = mem_new(seq_t, cap);
    size_t len = 1, i, r;
    prev[0] = (seq_t)1;
    if (N >= 1) {
        len = 3;
        prev[0] = prev[1] = prev[2] = (seq_t)1;
    }
    for (r = 2; r <= N; ++r) {
        size_t plen = len;
        len = 2 * r + 1;
        for (i = 0; i < len; ++i) {
            if (i == 0 || i == len - 1) { cur[i] = (seq_t)1; continue; }
            if ((r & 1) == 0 && (i == 1 || i == len - 2)) {
                cur[i] = (seq_t)(r / 2 + 1);
                continue;
            }
            seq_t s = (seq_t)0;
            if (i >= 2 && i - 2 < plen) s += prev[i - 2];
            if ((r & 1) == 0 && i - 1 < plen) s += prev[i - 1];
            if (i < plen) s += prev[i];
            cur[i] = s;
        }
        seq_t *t = prev; prev = cur; cur = t;
    }
    seq_t sum = (seq_t)0;
    for (i = 0; i < len; ++i) sum += prev[i] * prev[len - 1 - i];
    mem_free(prev);
    mem_free(cur);
    return sum;
}
