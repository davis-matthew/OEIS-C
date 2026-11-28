/*
 * A189669  Positions of 0 in A189668; complement of A189679.
 * https://oeis.org/A189669
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 0 in A189668, where A189668 is the
 *            fixed point of 0->010, 1->100; found by scanning A189668
 *            (a(3k-2)=a(k), a(3k-1)=1-a(k), a(3k)=0) and counting zeros
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A189668_bit(idx_t n)
{
    int flip = 0;
    while (n > 2) {
        idx_t r = n % 3;
        if (r == 0) return flip ? 1 : 0;
        if (r == 1) {
            n = (n + 2) / 3;
        } else {
            flip ^= 1;
            n = (n + 1) / 3;
        }
    }
    return (n == 1 ? 0 : 1) ^ flip;
}

seq_t a(idx_t n)
{
    idx_t m = 0;
    idx_t cnt = 0;
    while (cnt < n) {
        m++;
        if (A189668_bit(m) == 0) cnt++;
    }
    return (seq_t)m;
}
