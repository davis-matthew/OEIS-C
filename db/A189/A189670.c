/*
 * A189670  Positions of 1 in A189668; complement of A189669.
 * https://oeis.org/A189670
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = 3*n-2 if A189668(n)=1, else 3*n-1 (each block 3k-2..3k of
 *            A189668 holds exactly one 1)
 * Range:     u8 n <= 81, u16 n <= 81, u32 n <= 81, u64 n <= 81, u128 n <= 81,
 *            big any n
 * Validated: partial, pass, 81 terms through n = 81 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A189668_bit(idx_t n)
{
    int flip = 0;
    while (n > 2) {
        if (n % 3 == 0) return 0 ^ flip;
        if (n % 3 == 1) {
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
    seq_t m = (seq_t)n * 3;
    if (A189668_bit(n)) return m - 2;
    return m - 1;
}
