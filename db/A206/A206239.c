/*
 * A206239  Subsequence A005318(t_n), where t_n is the n-th triangular number
 *          (A000217).
 * https://oeis.org/A206239
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A005318(n*(n-1)/2), with A005318(0)=0, A005318(1)=1,
 *            A005318(m+1) = 2*A005318(m) - A005318(m - floor(1/2 + sqrt(2m)))
 * Range:     u8 n <= 4, u16 n <= 6, u32 n <= 8, u64 n <= 12, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 17 terms through n = 17 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stddef.h>
#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n) {
    idx_t t = n * (n - 1) / 2;
    seq_t *c = mem_new(seq_t, (size_t)t + 2);
    c[0] = 0;
    c[1] = 1;
    idx_t k = 0;
    for (idx_t m = 1; m < t; m++) {
        /* k = smallest with k*(k+1) >= 2m = floor(1/2 + sqrt(2m)) */
        while (k * (k + 1) < 2 * m) k++;
        c[m + 1] = 2 * c[m] - c[m - k];
    }
    seq_t r = c[t];
    mem_free(c);
    return r;
}
