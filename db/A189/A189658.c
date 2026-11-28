/*
 * A189658  Positions of 0 in A064990; complement of A189659.
 * https://oeis.org/A189658
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position (1-based) of the n-th 0 in A064990, i.e. the
 *            n-th m>=1 such that the number of 2's in the base-3 expansion of
 *            m-1 is even; found by linear scan
 * Range:     u8 n <= 86, u16 n <= 86, u32 n <= 86, u64 n <= 86, u128 n <= 86,
 *            big any n
 * Validated: partial, pass, 86 terms through n = 86 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A064990_a(idx_t n)
{
    int parity = 0;
    while (n) {
        if ((n % 3) == 2)
            parity ^= 1;
        n /= 3;
    }
    return parity;
}

seq_t a(idx_t n)
{
    idx_t count = 0;
    idx_t m = 0;
    for (;; m++) {
        if (A064990_a(m) == 0) {
            count++;
            if (count == n)
                return (seq_t)m + 1;
        }
    }
}
