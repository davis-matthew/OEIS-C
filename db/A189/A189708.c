/*
 * A189708  Positions of 1 in A189706; complement of A189707.
 * https://oeis.org/A189708
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A189706, where A189706 has
 *            b(3k-2)=0, b(3k-1)=1-b(k), b(3k)=1 (k>=1); computed by scanning
 * Range:     u8 n <= 79, u16 n <= 79, u32 n <= 79, u64 n <= 79, u128 n <= 79,
 *            big any n
 * Validated: partial, pass, 79 terms through n = 79 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>
#include <stdbool.h>

static int A189706_bit(idx_t k)
{
    int flip = 0;
    for (;;) {
        idx_t r = k % 3;
        if (r == 1) return flip;
        if (r == 0) return 1 ^ flip;
        flip ^= 1;
        k = (k + 1) / 3;
    }
}

seq_t a(idx_t n)
{
    idx_t count = 0, k = 0;
    while (count < n) {
        k++;
        if (A189706_bit(k)) count++;
    }
    return (seq_t)k;
}
