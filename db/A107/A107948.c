/*
 * A107948  Terms at positions 2^n of A107946 for n>=0.
 * https://oeis.org/A107948
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A107946(2^n) = sum of all terms of S(n-1) for n>=1, a(0)
 *            = 1, where S(0)={1} and S(k+1) = S(k) followed by the partial
 *            sums of S(k)
 * Range:     u8 n <= 5, u16 n <= 8, u32 n <= 11, u64 n <= 14, u128 n <= 14,
 *            big any n
 * Validated: partial, pass, 15 terms through n = 14 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdlib.h>
#include <stdbool.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return 1;

    size_t total = (size_t)1 << (n - 1);
    seq_t *buf = mem_new(seq_t, total);
    buf[0] = 1;
    size_t len = 1;

    while (len < total) {
        seq_t sum = 0;
        for (size_t i = 0; i < len; ++i) {
            sum += buf[i];
            buf[len + i] = sum;
        }
        len *= 2;
    }

    seq_t res = 0;
    for (size_t i = 0; i < total; ++i) res += buf[i];

    mem_free(buf);
    return res;
}
