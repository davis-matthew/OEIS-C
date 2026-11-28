/*
 * A131854  Numbers m such that A131851(m) = 0.
 * https://oeis.org/A131854
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 0 (m = 0 first) with A131851(m) = 0, where
 *            A131851(m) = Re(Sum d_k i^k) = (#set bits at positions 0 mod 4)
 *            - (#set bits at positions 2 mod 4). Computed by a linear search
 *            over m
 * Range:     u8 n <= 96, u16 n <= 10000, u32 n <= 10000, u64 n <= 10000,
 *            u128 n <= 10000, big any n
 * Validated: full, pass, 10000 terms through n = 10000 (2026-11-26)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A131854_pc(uint64_t x)
{
    int c = 0;
    while (x) { x &= x - 1; ++c; }
    return c;
}

seq_t a(idx_t n)
{
    uint64_t count = 0;
    uint64_t m = 0;
    for (;; ++m) {
        int re = A131854_pc(m & 0x1111111111111111ULL)
               - A131854_pc(m & 0x4444444444444444ULL);
        if (re == 0) {
            ++count;
            if (count == (uint64_t)n)
                return (seq_t)m;
        }
    }
}
