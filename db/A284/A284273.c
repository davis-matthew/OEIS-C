/*
 * A284273  Main diagonal of A284270.
 * https://oeis.org/A284273
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn, base
 * Formula:   a(n) = A277699(n) mod n = A048720(n, A065621(n)) mod n, where
 *            A065621(n) = n XOR ((n - lowbit(n)) << 1) and A048720 is the
 *            carryless (GF(2)[x]) product
 * Range:     u8 n <= 16, u16 n <= 256, u32 n <= 8192, u64 n <= 8192,
 *            u128 n <= 8192, big any n
 * Validated: full, pass, 8192 terms through n = 8192 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

seq_t a(idx_t n)
{
    seq_t nt = (seq_t)n;
    seq_t low = (seq_t)(n & (~n + 1));
    seq_t r = nt ^ ((nt - low) << 1);   /* A065621(n) */
    seq_t result = 0;
    idx_t j = n;
    while (j) {
        if (j & 1)
            result ^= r;
        r <<= 1;
        j >>= 1;
    }
    return result % nt;
}
