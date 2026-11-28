/*
 * A131863  Numbers m such that A131851(m) < 0.
 * https://oeis.org/A131863
 *
 * Offset:    1    (a(1) is the first term)
 * Keywords:  nonn
 * Formula:   a(n) = n-th m >= 1 with A131851(m) < 0, where A131851(m) =
 *            (number of 1-bits of m at positions = 0 mod 4) - (number of
 *            1-bits at positions = 2 mod 4). Found by linear search
 * Range:     u8 n <= 59, u16 n <= 59, u32 n <= 59, u64 n <= 59, u128 n <= 59,
 *            big any n
 * Validated: partial, pass, 59 terms through n = 59 (2026-11-21)
 * Helpers:   none
 *
 * Sequence data from the OEIS (https://oeis.org), licensed CC BY-SA 4.0.
 */

#include <stdint.h>

static int A131863_pc(uint64_t x)
{
    int c = 0;
    while (x) {
        x &= x - 1;
        ++c;
    }
    return c;
}

seq_t a(idx_t n)
{
    uint64_t m = 0;
    idx_t cnt = 0;
    while (cnt < n) {
        ++m;
        int plus = A131863_pc(m & 0x1111111111111111ULL);
        int minus = A131863_pc(m & 0x4444444444444444ULL);
        if (minus > plus)
            ++cnt;
    }
    return (seq_t)m;
}
