/*
 * A189288  Positions of 1 in A189215; complement of A189287.
 * https://oeis.org/A189288
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A189215, found by a linear
 *            scan. A189215: a(1)=1, a(2)=0; a(n)=a(n/3) if 3|n, else
 *            a(n)=1-a(n-floor(n/3))
 * Range:     u8 n <= 69, u16 n <= 69, u32 n <= 69, u64 n <= 69, u128 n <= 69,
 *            big any n
 * Validated: partial, pass, 69 terms through n = 69 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A189215_bit(idx_t m)
{
    int flips = 0;
    while (m > 2) {
        if (m % 3 == 0) {
            m /= 3;
        } else {
            m = m - m / 3;
            flips ^= 1;
        }
    }
    int base = (m == 1) ? 1 : 0;
    return base ^ flips;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    while (count < n) {
        m++;
        if (A189215_bit(m))
            count++;
    }
    return (seq_t)m;
}
