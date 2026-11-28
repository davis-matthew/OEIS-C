/*
 * A189633  Positions of 0 in A189632; complement of A189634.
 * https://oeis.org/A189633
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(2k+1), a(2k+2) are the two zeros of block k+1 of A189632
 *            (a(3k-2)=b(k), a(3k-1)=0, a(3k)=1-b(k)), with b = A189632,
 *            b(1)=0
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A189633_b(idx_t n)
{
    int flip = 0;
    while (n != 1) {
        idx_t r = n % 3;
        if (r == 2)
            return flip ? 1 : 0;
        if (r == 0) {
            flip ^= 1;
            n /= 3;
        } else {
            n = (n + 2) / 3;
        }
    }
    return flip;
}

seq_t a(idx_t n)
{
    idx_t k = (n - 1) / 2;
    idx_t j = (n - 1) % 2;
    int v = A189633_b(k + 1);
    seq_t base = (seq_t)3 * (seq_t)k + 1;
    if (v == 0)
        return base + (seq_t)j;
    return base + 1 + (seq_t)j;
}
