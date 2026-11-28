/*
 * A026518  a(n) = length of n-th run of identical symbols in A026517.
 * https://oeis.org/A026518
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = length of n-th run of identical symbols in A026517, where
 *            A026517(k) = 1 + (Thue-Morse t(5k)), k >= 0; computed by
 *            scanning runs
 * Range:     u8 n <= 90, u16 n <= 90, u32 n <= 90, u64 n <= 90, u128 n <= 90,
 *            big any n
 * Validated: partial, pass, 90 terms through n = 90 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A026518_bit(uint64_t k)
{
    uint64_t m = 5 * k;
    int p = 0;
    while (m) {
        p ^= (int)(m & 1);
        m >>= 1;
    }
    return p;
}

seq_t a(idx_t n)
{
    uint64_t i = 0;
    int cur = A026518_bit(0);
    idx_t r;
    for (r = 1; ; r++) {
        uint64_t len = 0;
        while (A026518_bit(i) == cur) {
            i++;
            len++;
        }
        if (r == n) return (seq_t)len;
        cur ^= 1;
    }
}
