/*
 * A129094  a(n) = A030067(2^n + 2^(n-1) - 1) for n>=1, where A030067 gives
 *          the semi-Fibonacci numbers.
 * https://oeis.org/A129094
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = A030067(3*2^(n-1) - 1), where A030067(1) = 1, A030067(2k)
 *            = A030067(k), A030067(2k+1) = A030067(2k) + A030067(2k-1)
 * Range:     u8 n <= 5, u16 n <= 7, u32 n <= 10, u64 n <= 14, u128 n <= 16,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 16 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdlib.h>
#include "../utils/mem.h"

seq_t a(idx_t n)
{
    if (n == 0) return (seq_t)0;
    idx_t m = (((idx_t)3) << (n - 1)) - 1;
    seq_t *c = mem_new(seq_t, (size_t)m + 1);
    c[1] = (seq_t)1;
    for (idx_t i = 2; i <= m; ++i) {
        if ((i & 1) == 0) c[i] = c[i >> 1];
        else c[i] = c[i - 1] + c[i - 2];
    }
    seq_t r = c[m];
    mem_free(c);
    return r;
}
