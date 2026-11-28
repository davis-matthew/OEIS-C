/*
 * A027315  Self-convolution of array T given by A026082.
 * https://oeis.org/A027315
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n} T(n,k)^2 where T is the array A026082 (rows
 *            n>=0); a(0)=1, a(1)=2, a(2)=6, a(3)=20
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 12, u64 n <= 22, u128 n <= 22,
 *            big any n
 * Validated: partial, pass, 23 terms through n = 22 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)1;
    if (n == 1) return (seq_t)2;
    if (n == 2) return (seq_t)6;
    if (n == 3) return (seq_t)20;

    size_t cap = (size_t)(2 * n + 1);
    seq_t *prev = mem_new(seq_t, cap);
    seq_t *cur = mem_new(seq_t, cap);

    static const int row4[9] = {1, 1, 4, 3, 6, 3, 4, 1, 1};
    for (size_t k = 0; k < 9; ++k) prev[k] = (seq_t)row4[k];

    for (idx_t r = 5; r <= n; ++r) {
        size_t last = (size_t)(2 * r);
        cur[0] = (seq_t)1;
        cur[last] = (seq_t)1;
        cur[1] = (seq_t)(r - 3);
        cur[last - 1] = (seq_t)(r - 3);
        for (size_t k = 2; k + 2 <= last; ++k) {
            cur[k] = prev[k - 2] + prev[k - 1] + prev[k];
        }
        seq_t *t = prev; prev = cur; cur = t;
    }

    seq_t sum = (seq_t)0;
    size_t len = (size_t)(2 * n + 1);
    for (size_t k = 0; k < len; ++k) {
        sum += prev[k] * prev[k];
    }
    mem_free(prev);
    mem_free(cur);
    return sum;
}
