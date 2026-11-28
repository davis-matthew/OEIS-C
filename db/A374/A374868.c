/*
 * A374868  Obverse convolution (2n+1)**A000032; see Comments.
 * https://oeis.org/A374868
 *
 * Offset:    0    (a(0) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = Product_{k=0..n} ((2k+1) + L(n-k)), L = A000032 (Lucas
 *            numbers)
 * Range:     u8 n <= 2, u16 n <= 4, u32 n <= 6, u64 n <= 11, u128 n <= 15,
 *            big any n
 * Validated: partial, pass, 16 terms through n = 15 (2026-11-21)
 * Helpers:   mem
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include "../utils/mem.h"

static seq_t A000032_a(idx_t n)
{
    seq_t x = 2, y = 1, t;
    idx_t i;
    if (n == 0)
        return x;
    for (i = 1; i < n; i++) {
        t = x + y;
        x = y;
        y = t;
    }
    return y;
}

seq_t a(idx_t n)
{
    seq_t *luc = mem_new(seq_t, (size_t)n + 1);
    idx_t k;
    seq_t prod = 1;
    luc[0] = 2;
    if (n >= 1)
        luc[1] = 1;
    for (k = 2; k <= n; k++)
        luc[k] = luc[k - 1] + luc[k - 2];
    for (k = 0; k <= n; k++)
        prod *= (seq_t)2 * (seq_t)k + 1 + luc[n - k];
    mem_free(luc);
    (void)A000032_a;
    return prod;
}
