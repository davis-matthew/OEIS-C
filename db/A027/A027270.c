/*
 * A027270  a(n) = Sum_{k=0..2n-3} T(n,k) * T(n,k+3), with T given by A026536.
 * https://oeis.org/A027270
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-3} T(n,k)*T(n,k+3), T = A026536 triangle
 *            (row n built by its recurrence)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 26, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 499 terms through n = 500 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    seq_t *prev = NULL;
    seq_t *cur = NULL;
    for (idx_t i = 0; i <= n; ++i) {
        idx_t len = 2 * i + 1;
        cur = mem_new(seq_t, (size_t)len);
        cur[0] = (seq_t)1;
        cur[2 * i] = (seq_t)1;
        if (i >= 1) {
            seq_t half = (seq_t)(i / 2);
            cur[1] = half;
            cur[2 * i - 1] = half;
        }
        if (i >= 2) {
            if ((i & 1) == 0) {
                for (idx_t j = 2; j + 2 <= 2 * i; ++j)
                    cur[j] = prev[j - 2] + prev[j - 1] + prev[j];
            } else {
                for (idx_t j = 2; j + 2 <= 2 * i; ++j)
                    cur[j] = prev[j - 2] + prev[j];
            }
        }
        if (prev) mem_free(prev);
        prev = cur;
    }
    seq_t sum = (seq_t)0;
    if (n >= 2) {
        for (idx_t k = 0; k + 3 <= 2 * n; ++k)
            sum += cur[k] * cur[k + 3];
    }
    mem_free(cur);
    return sum;
}
