/*
 * A107958  a(n) = term at position 2^n in A107957.
 * https://oeis.org/A107958
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A107957(2^n - 1) = Sum_{k=0..2^n-1} b(k), where b(0) = 1,
 *            b(k) = b(k-1) + b(k - 2^floor(log2 k)) for k >= 1
 * Range:     u8 n <= 3, u16 n <= 6, u32 n <= 9, u64 n <= 12, u128 n <= 12,
 *            big any n
 * Validated: partial, pass, 13 terms through n = 12 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    idx_t N = (((idx_t)1) << n) - 1;
    seq_t *b = mem_new(seq_t, (size_t)N + 1);
    seq_t sum = 1;
    b[0] = 1;
    idx_t p = 1;
    for (idx_t k = 1; k <= N; ++k) {
        if (k >= 2 * p) p *= 2;
        b[k] = b[k - 1] + b[k - p];
        sum += b[k];
    }
    mem_free(b);
    return sum;
}
