/*
 * A189818  Positions of 1 in A189816; complement of A189817.
 * https://oeis.org/A189818
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = position of the n-th 1 in A189816, where A189816 has
 *            b(1)=0, b(3k-2)=0, b(3k-1)=1-b(k), b(3k)=1-b(k). Found by a
 *            linear scan
 * Range:     u8 n <= 114, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A189816_bit(uint64_t m) {
    int flips = 0;
    for (;;) {
        if (m == 1) break;
        uint64_t r = m % 3;
        if (r == 1) break;
        flips ^= 1;
        m = (r == 2) ? (m + 1) / 3 : m / 3;
    }
    return flips; /* base value is 0 */
}

seq_t a(idx_t n) {
    uint64_t cnt = 0, m = 0;
    while (cnt < (uint64_t)n) {
        m++;
        if (A189816_bit(m)) cnt++;
    }
    return (seq_t)m;
}
