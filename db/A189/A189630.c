/*
 * A189630  Positions of 1 in A189628; complement of A189629.
 * https://oeis.org/A189630
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 3*n - A189628(n), where A189628(1)=0 is the fixed point
 *            of 0->001, 1->010, i.e. A189628(3k-2)=0,
 *            A189628(3k-1)=A189628(k), A189628(3k)=1-A189628(k). Each block
 *            (3k-2,3k-1,3k) of A189628 holds exactly one 1, at 3k if
 *            A189628(k)=0, else at 3k-1
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A189628_a(idx_t n)
{
    if ((n % 3) == 1)
        return 0;
    if ((n % 3) == 2)
        return A189628_a((n + 1) / 3);
    return 1 - A189628_a(n / 3);
}

seq_t a(idx_t n)
{
    return (seq_t)n * 3 - (seq_t)A189628_a(n);
}
