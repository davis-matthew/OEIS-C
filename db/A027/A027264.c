/*
 * A027264  a(n) = Sum_{k=0..2n-2} T(n,k) * T(n,k+2), with T given by A026519.
 * https://oeis.org/A027264
 *
 * Offset:    2    (a(2) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Sum_{k=0..2n-2} T(n,k)*T(n,k+2), T = A026519 rows built
 *            by the recurrence (T(0,0)=1)
 * Range:     u8 n <= 4, u16 n <= 7, u32 n <= 13, u64 n <= 26, u128 n <= 51,
 *            big any n
 * Validated: full, pass, 999 terms through n = 1000 (2026-11-26)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    size_t N = (size_t)n;
    size_t maxlen = 2 * N + 1;
    seq_t *prev = mem_new(seq_t, maxlen);
    seq_t *curr = mem_new(seq_t, maxlen);
    seq_t result = 0;
    if (!prev || !curr) {
        mem_free(prev);
        mem_free(curr);
        return (seq_t)0;
    }
    prev[0] = 1;
    for (size_t i = 1; i <= N; ++i) {
        size_t len = 2 * i + 1;
        curr[0] = 1;
        curr[len - 1] = 1;
        seq_t mid = (seq_t)((i + 1) / 2);
        curr[1] = mid;
        curr[len - 2] = mid;
        for (size_t j = 2; j + 2 < len; ++j) {
            if ((i & 1) == 0) curr[j] = prev[j - 2] + prev[j];
            else curr[j] = prev[j - 2] + prev[j - 1] + prev[j];
        }
        seq_t *t = prev; prev = curr; curr = t;
    }
    for (size_t k = 0; k + 2 <= 2 * N; ++k) {
        result += prev[k] * prev[k + 2];
    }
    mem_free(prev);
    mem_free(curr);
    return result;
}
